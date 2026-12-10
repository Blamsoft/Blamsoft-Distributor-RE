#include <math.h>
#include <stdlib.h>
#include "Jukebox.h"
#include "PolyCV.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

#define my_fmax(a, b) (((a) > (b)) ? (a) : (b))
#define my_fmin(a, b) (((a) < (b)) ? (a) : (b))
#define my_fabs(a) (((a) < 0) ? -(a) : (a))
#define my_abs(a) (((a) < 0) ? -(a) : (a))

void dsp_t::voiceAssign(note_t *note) {
	// Make sure there is an assignable voice
	int assignable_voices = 0;
	for (int i = 0; i < NUM_VOICES; i++) {
		if (voices[i].assignable) {
			assignable_voices++;
		}
	}
	if (!assignable_voices) {
		return;
	}
	int group_size = assignable_voices;
	if (properties->combination == COMBINATION_SINGLE) {
		if (1 <= assignable_voices) {
			group_size = 1;
		}
	}
	else if (properties->combination == COMBINATION_DOUBLE) {
		if (2 <= assignable_voices) {
			group_size = 2;
		}
	}
	else if (properties->combination == COMBINATION_QUAD) {
		if (4 <= assignable_voices) {
			group_size = 4;
		}
	}
	else if (properties->combination == COMBINATION_UNISON) {
		if (8 <= assignable_voices) {
			group_size = NUM_VOICES;
		}
	}
	for (int group_i = 0; group_i < group_size; group_i++) {
		// Resassignment
		if (!properties->reassign && !properties->freeze) {
			int best_diff = 127;
			for (int i = 0; i < NUM_VOICES; i++) {
				int diff = my_abs(voices[i].lastMidiNum - note->midiNum);
				if (diff < best_diff && voices[i].assignable && !voices[i].note) {
					best_diff = diff;
					nextVoice = i;
					if (diff == 0) {
						break;
					}
				}
			}
		}
		// Assignment
		if (voices[nextVoice].note) {
			voices[nextVoice].steal = true;
		}
		voices[nextVoice].note = note;
		voices[nextVoice].lastMidiNum = note->midiNum;
		voices[nextVoice].hold = properties->hold;
		voices[nextVoice].sustain = properties->sustain_with_cv > 0;
		lastVoice = nextVoice;
		if (properties->chord) {
			bool duplicate = false;
			for (int i = 0; i < NUM_VOICES; i++) {
				if (chord[i] == note->midiNum) {
					duplicate = true;
					break;
				}
			}
			if (!duplicate) {
				for (int i = 0; i < NUM_VOICES; i++) {
					if (chord[i] == 0) {
						chord[i] = note->midiNum;
						if (note->midiNum < chordRoot) {
							chordRoot = note->midiNum;
						}
						break;
					}
				}
			}
		}
		if (properties->freeze) {
			continue;
		}
		// Find next voice
		if (properties->order_selection == ORDER_SELECTION_POSITIVE) {
			int fallback = nextVoice;
			int count = 0;
			do {
				nextVoice++;
				nextVoice %= NUM_VOICES;
				if (count && voices[nextVoice].assignable) {
					break;
				}
				if (nextVoice == fallback) {
					count++;
				}
			} while (voices[nextVoice].note || !voices[nextVoice].assignable);
		}
		else if (properties->order_selection == ORDER_SELECTION_NEGATIVE) {
			int fallback = nextVoice;
			int count = 0;
			do {
				nextVoice--;
				if (nextVoice < 0) {
					nextVoice += NUM_VOICES;
				}
				if (count && voices[nextVoice].assignable) {
					break;
				}
				if (nextVoice == fallback) {
					count++;
				}
			} while (voices[nextVoice].note || !voices[nextVoice].assignable);
		}
		else if (properties->order_selection == ORDER_SELECTION_POSITIVE_NEGATIVE) {
			int fallback = nextVoice;
			int count = 0;
			do {
				if (increasing) {
					if (nextVoice < NUM_VOICES-1) {
						nextVoice++;
					}
					if (nextVoice == NUM_VOICES-1) {
						increasing = false;
					}
				}
				else {
					if (nextVoice > 0) {
						nextVoice--;
					}
					if (nextVoice == 0) {
						increasing = true;
					}
				}
				if (count >= 2 && voices[nextVoice].assignable) {
					break;
				}
				if (nextVoice == fallback) {
					count++;
				}
			} while (voices[nextVoice].note || !voices[nextVoice].assignable);
		}
		else { // ORDER_SELECTION_RANDOM
			int count = 0;
			do {
				nextVoice = rand() % NUM_VOICES;
				if (count >= 10 && voices[nextVoice].assignable) {
					break;
				}
				count++;
			} while (voices[nextVoice].note || !voices[nextVoice].assignable);
		}
	}
}

void dsp_t::voiceUnassign(note_t *note, bool force) {
	for (int i = 0; i < NUM_VOICES; i++) {
		if (voices[i].note == note) {
			if ((!voices[i].hold && !voices[i].sustain) || force) {
				//WriteDebug("Unassign Found: %d\n", voices[i].note->midiNum);
				voices[i].note->isOn = false;
				voices[i].note = NULL;
			}
		}
	}
	if (!properties->reset && !properties->continuous) {
		// try previous voice
		nextVoice = lastVoice;
	}
	else if (properties->reset && !properties->continuous) {
		// reset
		nextVoice = properties->start_position;		
	}
	else if (!properties->reset && properties->continuous) {
		// do nothing
	}
	else if (properties->reset && properties->continuous) {
		// if the start voice is free then reset
		if (!(voices+properties->start_position)->note) {
			nextVoice = properties->start_position;	
		}
	}
}

void dsp_t::processVoices(void) {
	// Clear stale sustained notes
	for (int i = 0; i < NUM_VOICES; i++) {
		if (voices[i].note) {
			if (!voices[i].note->isPressed && !voices[i].hold && !voices[i].sustain) {
				voices[i].note->isOn = false;
				voices[i].note = NULL;
			}
		}
	}
	// Make sure there is an assignable voice
	int assignable_voices = 0;
	for (int i = 0; i < NUM_VOICES; i++) {
		if (voices[i].assignable) {
			assignable_voices++;
		}
	}
	if (!assignable_voices) {
		return;
	}
	if (properties->freeze) {
		return;
	}
	// Find next voice from cv
	if (properties->cv_in_voice_connected) {
		if (properties->voice_polarity == VOICE_POLARITY_UNIPOLOAR) {
			nextVoice = (int)((properties->cv_in_voice_value)*(NUM_VOICES - 1) + 0.5);
			if (nextVoice < 0) {
				nextVoice = 0;
			}
		}
		else { // VOICE_POLARITY_BIPOLAR
			nextVoice = (int)((0.5 + 0.5*properties->cv_in_voice_value)*(NUM_VOICES - 1) + 0.5);
		}
	}
	// Find next voice if all were full
	if (properties->order_selection == ORDER_SELECTION_POSITIVE) {
		int fallback = nextVoice;
		int count = 0;
		while (voices[nextVoice].note || !voices[nextVoice].assignable) {
			nextVoice++;
			nextVoice %= NUM_VOICES;
			if (nextVoice == fallback) {
				count++;
			}
			if (count && voices[nextVoice].assignable) {
				break;
			}
		}
	}
	else if (properties->order_selection == ORDER_SELECTION_NEGATIVE) {
		int fallback = nextVoice;
		int count = 0;
		while (voices[nextVoice].note || !voices[nextVoice].assignable) {
			nextVoice--;
			if (nextVoice < 0) {
				nextVoice += NUM_VOICES;
			}
			if (nextVoice == fallback) {
				count++;
			}
			if (count && voices[nextVoice].assignable) {
				break;
			}
		}
	}
	else if (properties->order_selection == ORDER_SELECTION_POSITIVE_NEGATIVE) {
		int fallback = nextVoice;
		int count = 0;
		while (voices[nextVoice].note || !voices[nextVoice].assignable) {
			if (increasing) {
				if (nextVoice < NUM_VOICES-1) {
					nextVoice++;
				}
				if (nextVoice == NUM_VOICES-1) {
					increasing = false;
				}
			}
			else {
				if (nextVoice > 0) {
					nextVoice--;
				}
				if (nextVoice == 0) {
					increasing = true;
				}
			}
			if (nextVoice == fallback) {
				count++;
			}
			if (count >= 2 && voices[nextVoice].assignable) {
				break;
			}
		}
	}
	else { // ORDER_SELECTION_RANDOM
		int count = 0;
		while (voices[nextVoice].note || !voices[nextVoice].assignable) {
			nextVoice = rand() % NUM_VOICES;
			count++;
			if (count >= 10 && voices[nextVoice].assignable) {
				break;
			}
		}
	}
}

void dsp_t::processLamps(void) {
	// leaky
	// Process LEDs
	if ((voices+0)->note && (voices+0)->note->isOn) {
		outputs->voice_lamp_1 = 10;
	}
	else {
		outputs->voice_lamp_1 = 0;
	}
	if ((voices+1)->note && (voices+1)->note->isOn) {
		outputs->voice_lamp_2 = 10;
	}
	else {
		outputs->voice_lamp_2 = 0;
	}
	if ((voices+2)->note && (voices+2)->note->isOn) {
		outputs->voice_lamp_3 = 10;
	}
	else {
		outputs->voice_lamp_3 = 0;
	}
	if ((voices+3)->note && (voices+3)->note->isOn) {
		outputs->voice_lamp_4 = 10;
	}
	else {
		outputs->voice_lamp_4 = 0;
	}
	if ((voices+4)->note && (voices+4)->note->isOn) {
		outputs->voice_lamp_5 = 10;
	}
	else {
		outputs->voice_lamp_5 = 0;
	}
	if ((voices+5)->note && (voices+5)->note->isOn) {
		outputs->voice_lamp_6 = 10;
	}
	else {
		outputs->voice_lamp_6 = 0;
	}
	if ((voices+6)->note && (voices+6)->note->isOn) {
		outputs->voice_lamp_7 = 10;
	}
	else {
		outputs->voice_lamp_7 = 0;
	}
	if ((voices+7)->note && (voices+7)->note->isOn) {
		outputs->voice_lamp_8 = 10;
	}
	else {
		outputs->voice_lamp_8 = 0;
	}
}

void dsp_t::processSpinner(void) {
	double angle = 360*nextVoice/8.0;
	while (360*spinner - angle >= 180) {
		angle += 360;
	}
	while (angle - 360*spinner > 180) {
		angle -= 360;
	}
	spinner = (float)spinner_pole->tick(properties->system_sample_rate, angle/360, 0.95);
	if (spinner >= 0) {
		outputs->spinner = (float)spinner - (int)spinner;
	}
	else {
		outputs->spinner = (float)1.0 + (float)spinner - (int)spinner;
	}
	//WriteDebug("Spinner: %f\n", spinner);
}

void dsp_t::processData(void) {
	// Hold Mode
	if (properties->hold && !hold_prev) {
		for (int i = 0; i < NUM_VOICES; i++) {
			if((voices+i)->hold) {
				(voices+i)->hold = false;
			}
		}
	}
	else if (!properties->hold && hold_prev) {
		for (int i = 0; i < NUM_VOICES; i++) {
			if((voices+i)->note && !(voices+i)->hold) {
				(voices+i)->hold = true;
			}
		}
	}
	hold_prev = properties->hold;
	// Chord Mode
	if (properties->chord && !chord_prev) {
		if (chordMode) {
			for (int i = 0; i < NUM_VOICES; i++) {
				if ((voices+i)->note && (voices+i)->note->tag != chordRoot) {
					voiceUnassign((voices+i)->note, false);
				}
			}
		}
		chordRoot = 127;
		for (int i = 0; i < NUM_VOICES; i++) {
			if((voices+i)->note && (voices+i)->note->isOn) {
				chord[i] = (voices+i)->note->midiNum;
				(voices+i)->note->tag = (voices+i)->note->midiNum;
				(voices+i)->hold = false;
				if (chord[i] < chordRoot) {
					chordRoot = chord[i];
				}
			}
			else {
				chord[i] = 0;
			}
		}
	}
	else if (!properties->chord && chord_prev) {
		for (int i = 0; i < NUM_VOICES; i++) {
			if((voices+i)->note) {
				int free = -1;
				bool duplicate = false;
				for (int j = 0; j < NUM_VOICES; j++) {
					if (!chord[j]) {
						free = j;		
					}
					if (chord[j] == (voices+i)->note->midiNum) {
						duplicate = true;
						break;
					}
				}
				if (free > 0 && !duplicate) {
					chord[free] = (voices+i)->note->midiNum;
					if (chord[free] < chordRoot) {
						chordRoot = chord[free];
					}
				}
			}
		}
	}
	chord_prev = properties->chord;
	int num_chord_voices = 0;
	for (int i = 0; i < NUM_VOICES; i++) {
		if (chord[i]) {
			num_chord_voices++;
		}
	}
	if (num_chord_voices && !properties->chord) {
		chordMode = true;
	}
	else {
		chordMode = false;
	}
	// Sustain
	if (properties->sustain_with_cv > 0) {
		for (int i = 0; i < NUM_VOICES; i++) {
			if ((voices+i)->note) {
				(voices+i)->sustain = true;
			}
		}
	}
	else {
		for (int i = 0; i < NUM_VOICES; i++) {
			if ((voices+i)->note) {
				(voices+i)->sustain = false;
			}
		}
	}
	// Voices
	if (properties->auto_selection == AUTO_SELECTION_MANUAL) {
		for (int i = 0; i < NUM_VOICES; i++) {
			if (i <= properties->num_voices) {
				(voices+i)->assignable = true;
			}
			else {
				(voices+i)->assignable = false;
			}
		}
	}
	else { // auto
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_1_connected || properties->cv_out_note_1_connected) {
			(voices+0)->assignable = true;
		}
		else {
			(voices+0)->assignable = false;
		}
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_2_connected || properties->cv_out_note_2_connected) {
			(voices+1)->assignable = true;
		}
		else {
			(voices+1)->assignable = false;
		}
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_3_connected || properties->cv_out_note_3_connected) {
			(voices+2)->assignable = true;
		}
		else {
			(voices+2)->assignable = false;
		}
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_4_connected || properties->cv_out_note_4_connected) {
			(voices+3)->assignable = true;
		}
		else {
			(voices+3)->assignable = false;
		}
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_5_connected || properties->cv_out_note_5_connected) {
			(voices+4)->assignable = true;
		}
		else {
			(voices+4)->assignable = false;
		}
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_6_connected || properties->cv_out_note_6_connected) {
			(voices+5)->assignable = true;
		}
		else {
			(voices+5)->assignable = false;
		}
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_7_connected || properties->cv_out_note_7_connected) {
			(voices+6)->assignable = true;
		}
		else {
			(voices+6)->assignable = false;
		}
		if (properties->mode == MODE_POLYPHONIC || properties->cv_out_gate_8_connected || properties->cv_out_note_8_connected) {
			(voices+7)->assignable = true;
		}
		else {
			(voices+7)->assignable = false;
		}
	}
	// handle reset if the switch changes
	if (properties->reset && !properties->continuous) {
		// reset
		nextVoice = properties->start_position;		
	}
	else if (properties->reset && properties->continuous) {
		// if the start voice is free then reset
		if (!(voices+properties->start_position)->note) {
			nextVoice = properties->start_position;	
		}
	}
}

void dsp_t::push_note_event(int channel, int note) {
	if (properties->mode == MODE_POLYPHONIC) {
		polycv_sender->push_note_event((TJBox_UInt8)channel, (TJBox_UInt8)note);
	}
}

void dsp_t::push_gate_event(int channel, int gate) {
	if (properties->mode == MODE_POLYPHONIC) {
		polycv_sender->push_gate_event((TJBox_UInt8)channel, (TJBox_UInt8)gate);
	}
}

void dsp_t::processOutputs(void) {
	if (properties->mode == MODE_POLYPHONIC && mode_prev == MODE_MONOPHONIC) {
		for (int i = 0; i < 8; i++) {
			push_gate_event(i, 0);
			push_note_event(i, 0);
		}
	}
	// Note and gate
	// Voice 1
	if ((voices+0)->note) {
		if ((voices+0)->steal) {
			outputs->cv_out_gate_1 = 0;
            push_gate_event(0, 0);
			(voices+0)->steal = false;
		}
		else {
			outputs->cv_out_gate_1 = (float)((voices+0)->note->velocity/127.0);
		}
		outputs->cv_out_note_1 = (float)(((voices+0)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_1 != cv_out_gate_prev[0] || outputs->cv_out_note_1 != cv_out_note_prev[0]) {
			push_note_event(0, (voices+0)->note->midiNum+12*(properties->octave-3));
			push_gate_event(0, (voices+0)->note->velocity); 
		}
	}
	else {
		outputs->cv_out_gate_1 = (float)0.0;
		if (outputs->cv_out_gate_1 != cv_out_gate_prev[0]) {
			push_gate_event(0, 0); 
		}
	}
	cv_out_gate_prev[0] = outputs->cv_out_gate_1;
	cv_out_note_prev[0] = outputs->cv_out_note_1;
	// Voice 2
	if ((voices+1)->note) {
		if ((voices+1)->steal) {
			outputs->cv_out_gate_2 = 0;
            push_gate_event(1, 0);
			(voices+1)->steal = false;
		}
		else {
			outputs->cv_out_gate_2 = (float)((voices+1)->note->velocity/127.0);
		}
		outputs->cv_out_note_2 = (float)(((voices+1)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_2 != cv_out_gate_prev[1] || outputs->cv_out_note_2 != cv_out_note_prev[1]) {
			push_note_event(1, (voices+1)->note->midiNum+12*(properties->octave-3));
			push_gate_event(1, (voices+1)->note->velocity);  
		}
	}
	else {
		outputs->cv_out_gate_2 = (float)0.0;
		if (outputs->cv_out_gate_2 != cv_out_gate_prev[1]) {
			push_gate_event(1, 0);  
		}
	}
	cv_out_gate_prev[1] = outputs->cv_out_gate_2;
	cv_out_note_prev[1] = outputs->cv_out_note_2;
	// Voice 3
	if ((voices+2)->note) {
		if ((voices+2)->steal) {
			outputs->cv_out_gate_3 = 0;
            push_gate_event(2, 0);
			(voices+2)->steal = false;
		}
		else {
			outputs->cv_out_gate_3 = (float)((voices+2)->note->velocity/127.0);
		}
		outputs->cv_out_note_3 = (float)(((voices+2)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_3 != cv_out_gate_prev[2] || outputs->cv_out_note_3 != cv_out_note_prev[2]) {
			push_note_event(2, (voices+2)->note->midiNum+12*(properties->octave-3));
			push_gate_event(2, (voices+2)->note->velocity); 
		}
	}
	else {
		outputs->cv_out_gate_3 = (float)0.0;
		if (outputs->cv_out_gate_3 != cv_out_gate_prev[2]) {
			push_gate_event(2, 0);  
		}
	}
	cv_out_gate_prev[2] = outputs->cv_out_gate_3;
	cv_out_note_prev[2] = outputs->cv_out_note_3;
	// Voice 4
	if ((voices+3)->note) {
		if ((voices+3)->steal) {
			outputs->cv_out_gate_4 = 0;
            push_gate_event(3, 0);
			(voices+3)->steal = false;
		}
		else {
			outputs->cv_out_gate_4 = (float)((voices+3)->note->velocity/127.0);
		}
		outputs->cv_out_note_4 = (float)(((voices+3)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_4 != cv_out_gate_prev[3] || outputs->cv_out_note_4 != cv_out_note_prev[3]) {
			push_note_event(3, (voices+3)->note->midiNum+12*(properties->octave-3));
			push_gate_event(3, (voices+3)->note->velocity); 
		}
	}
	else {
		outputs->cv_out_gate_4 = (float)0.0;
		if (outputs->cv_out_gate_4 != cv_out_gate_prev[3]) {
			push_gate_event(3, 0);  
		}
	}
	cv_out_gate_prev[3] = outputs->cv_out_gate_4;
	cv_out_note_prev[3] = outputs->cv_out_note_4;
	// Voice 5
	if ((voices+4)->note) {
		if ((voices+4)->steal) {
			outputs->cv_out_gate_5 = 0;
            push_gate_event(4, 0);
			(voices+4)->steal = false;
		}
		else {
			outputs->cv_out_gate_5 = (float)((voices+4)->note->velocity/127.0);
		}
		outputs->cv_out_note_5 = (float)(((voices+4)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_5 != cv_out_gate_prev[4] || outputs->cv_out_note_5 != cv_out_note_prev[4]) {
			push_note_event(4, (voices+4)->note->midiNum+12*(properties->octave-3));
			push_gate_event(4, (voices+4)->note->velocity);  
		}
	}
	else {
		outputs->cv_out_gate_5 = (float)0.0;
		if (outputs->cv_out_gate_5 != cv_out_gate_prev[4]) {
			push_gate_event(4, 0);  
		}
	}
	cv_out_gate_prev[4] = outputs->cv_out_gate_5;
	cv_out_note_prev[4] = outputs->cv_out_note_5;
	// Voice 6
	if ((voices+5)->note) {
		if ((voices+5)->steal) {
			outputs->cv_out_gate_6 = 0;
            push_gate_event(5, 0);
			(voices+5)->steal = false;
		}
		else {
			outputs->cv_out_gate_6 = (float)((voices+5)->note->velocity/127.0);
		}
		outputs->cv_out_note_6 = (float)(((voices+5)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_6 != cv_out_gate_prev[5] || outputs->cv_out_note_6 != cv_out_note_prev[5]) {
			push_note_event(5, (voices+5)->note->midiNum+12*(properties->octave-3));
			push_gate_event(5, (voices+5)->note->velocity);  
		}
	}
	else {
		outputs->cv_out_gate_6 = (float)0.0;
		if (outputs->cv_out_gate_6 != cv_out_gate_prev[5]) {
			push_gate_event(5, 0);  
		}
	}
	cv_out_gate_prev[5] = outputs->cv_out_gate_6;
	cv_out_note_prev[5] = outputs->cv_out_note_6;
	// Voice 7
	if ((voices+6)->note) {
		if ((voices+6)->steal) {
			outputs->cv_out_gate_7 = 0;
            push_gate_event(6, 0);
			(voices+6)->steal = false;
		}
		else {
			outputs->cv_out_gate_7 = (float)((voices+6)->note->velocity/127.0);
		}
		outputs->cv_out_note_7 = (float)(((voices+6)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_7 != cv_out_gate_prev[6] || outputs->cv_out_note_7 != cv_out_note_prev[6]) {
			push_note_event(6, (voices+6)->note->midiNum+12*(properties->octave-3));
			push_gate_event(6, (voices+6)->note->velocity);  
		}
	}
	else {
		outputs->cv_out_gate_7 = (float)0.0;
		if (outputs->cv_out_gate_7 != cv_out_gate_prev[6]) {
			push_gate_event(6, 0);  
		}
	}
	cv_out_gate_prev[6] = outputs->cv_out_gate_7;
	cv_out_note_prev[6] = outputs->cv_out_note_7;
	// Voice 8
	if ((voices+7)->note) {
		if ((voices+7)->steal) {
			outputs->cv_out_gate_8 = 0;
            push_gate_event(7, 0);
			(voices+7)->steal = false;
		}
		else {
			outputs->cv_out_gate_8 = (float)((voices+7)->note->velocity/127.0);
		}
		outputs->cv_out_note_8 = (float)(((voices+7)->note->midiNum+12*(properties->octave-3))/127.0);
		if (outputs->cv_out_gate_8 != cv_out_gate_prev[7] || outputs->cv_out_note_8 != cv_out_note_prev[7]) {
			push_note_event(7, (voices+7)->note->midiNum+12*(properties->octave-3));
			push_gate_event(7, (voices+7)->note->velocity); 
		}
	}
	else {
		outputs->cv_out_gate_8 = (float)0.0;
		if (outputs->cv_out_gate_8 != cv_out_gate_prev[7]) {
			push_gate_event(7, 0);  
		}
	}
	cv_out_gate_prev[7] = outputs->cv_out_gate_8;
	cv_out_note_prev[7] = outputs->cv_out_note_8;
	// PolyCV
	if (properties->mode == MODE_POLYPHONIC) {
		// Polynote
		float cv_out_note = polycv_sender->pop_polynote_value();
		if (properties->cv_out_note_1_connected) {
			outputs->cv_out_note_1 = cv_out_note;
		}
		if (properties->cv_out_note_2_connected) {
			outputs->cv_out_note_2 = cv_out_note;
		}
		if (properties->cv_out_note_3_connected) {
			outputs->cv_out_note_3 = cv_out_note;
		}
		if (properties->cv_out_note_4_connected) {
			outputs->cv_out_note_4 = cv_out_note;
		}
		if (properties->cv_out_note_5_connected) {
			outputs->cv_out_note_5 = cv_out_note;
		}
		if (properties->cv_out_note_6_connected) {
			outputs->cv_out_note_6 = cv_out_note;
		}
		if (properties->cv_out_note_7_connected) {
			outputs->cv_out_note_7 = cv_out_note;
		}
		if (properties->cv_out_note_8_connected) {
			outputs->cv_out_note_8 = cv_out_note;
		}

		// Polygate
		float cv_out_gate = polycv_sender->pop_polygate_value();
		if (properties->cv_out_gate_1_connected) {
			outputs->cv_out_gate_1 = cv_out_gate;
		}
		if (properties->cv_out_gate_2_connected) {
			outputs->cv_out_gate_2 = cv_out_gate;
		}
		if (properties->cv_out_gate_3_connected) {
			outputs->cv_out_gate_3 = cv_out_gate;
		}
		if (properties->cv_out_gate_4_connected) {
			outputs->cv_out_gate_4 = cv_out_gate;
		}
		if (properties->cv_out_gate_5_connected) {
			outputs->cv_out_gate_5 = cv_out_gate;
		}
		if (properties->cv_out_gate_6_connected) {
			outputs->cv_out_gate_6 = cv_out_gate;
		}
		if (properties->cv_out_gate_7_connected) {
			outputs->cv_out_gate_7 = cv_out_gate;
		}
		if (properties->cv_out_gate_8_connected) {
			outputs->cv_out_gate_8 = cv_out_gate;
		}
	}
	else {
		// not polyphonic
		if (mode_prev == MODE_POLYPHONIC) {
			outputs->cv_out_note_1 = 0;
			outputs->cv_out_note_2 = 0;
			outputs->cv_out_note_3 = 0;
			outputs->cv_out_note_4 = 0;
			outputs->cv_out_note_5 = 0;
			outputs->cv_out_note_6 = 0;
			outputs->cv_out_note_7 = 0;
			outputs->cv_out_note_8 = 0;
		}
	}
	mode_prev = properties->mode;
	// Performance
	outputs->cv_out_pitch_1 = (float)(2*(properties->pitch_bend_with_cv - 0.5));
	outputs->cv_out_pitch_2 = (float)(2*(properties->pitch_bend_with_cv - 0.5));
	outputs->cv_out_pitch_3 = (float)(2*(properties->pitch_bend_with_cv - 0.5));
	outputs->cv_out_pitch_4 = (float)(2*(properties->pitch_bend_with_cv - 0.5));
	outputs->cv_out_pitch_5 = (float)(2*(properties->pitch_bend_with_cv - 0.5));
	outputs->cv_out_pitch_6 = (float)(2*(properties->pitch_bend_with_cv - 0.5));
	outputs->cv_out_pitch_7 = (float)(2*(properties->pitch_bend_with_cv - 0.5));
	outputs->cv_out_pitch_8 = (float)(2*(properties->pitch_bend_with_cv - 0.5));

	outputs->cv_out_mw_1 = properties->mod_wheel_with_cv;
	outputs->cv_out_mw_2 = properties->mod_wheel_with_cv;
	outputs->cv_out_mw_3 = properties->mod_wheel_with_cv;
	outputs->cv_out_mw_4 = properties->mod_wheel_with_cv;
	outputs->cv_out_mw_5 = properties->mod_wheel_with_cv;
	outputs->cv_out_mw_6 = properties->mod_wheel_with_cv;
	outputs->cv_out_mw_7 = properties->mod_wheel_with_cv;
	outputs->cv_out_mw_8 = properties->mod_wheel_with_cv;

	outputs->cv_out_pressure_1 = properties->pressure_with_cv;
	outputs->cv_out_pressure_2 = properties->pressure_with_cv;
	outputs->cv_out_pressure_3 = properties->pressure_with_cv;
	outputs->cv_out_pressure_4 = properties->pressure_with_cv;
	outputs->cv_out_pressure_5 = properties->pressure_with_cv;
	outputs->cv_out_pressure_6 = properties->pressure_with_cv;
	outputs->cv_out_pressure_7 = properties->pressure_with_cv;
	outputs->cv_out_pressure_8 = properties->pressure_with_cv;

	outputs->cv_out_sustain_1 = properties->sustain_with_cv;
	outputs->cv_out_sustain_2 = properties->sustain_with_cv;
	outputs->cv_out_sustain_3 = properties->sustain_with_cv;
	outputs->cv_out_sustain_4 = properties->sustain_with_cv;
	outputs->cv_out_sustain_5 = properties->sustain_with_cv;
	outputs->cv_out_sustain_6 = properties->sustain_with_cv;
	outputs->cv_out_sustain_7 = properties->sustain_with_cv;
	outputs->cv_out_sustain_8 = properties->sustain_with_cv;
}

void dsp_t::processInputs(void) {
	// Note and gate
	bool polygate_valid = false;
	if (properties->cv_in_gate_connected && properties->cv_in_gate_value < 0) {
		if (polycv_receiver->gate_handshake((TJBox_Float32)properties->cv_in_gate_value) == 1) {
			polygate_valid = true;
		}
	}
	else {
		polycv_receiver->reset_gate_handshake();
	}
	bool polynote_valid = false;
	if (properties->cv_in_note_connected && properties->cv_in_note_value < 0) {
		if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_note_value) == 1) {
			polynote_valid = true;
		}
	}
	else {
		polycv_receiver->reset_note_handshake();
	}
	if (polygate_valid && polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_values((TJBox_Float32)properties->cv_in_note_value, (TJBox_Float32)properties->cv_in_gate_value);
		while (polycv_receiver->pop_event(&my_event)) {
			// Process Event
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			note(0, my_event.note, my_event.gate);
		}
	}
	else {
		bool gate_change = false;
		if (properties->cv_in_gate_connected && properties->cv_in_gate_value >= 0) {
			if (properties->cv_in_gate_value != gate_value_prev) {
				int startIndex = 0;
				int midiNum = 60;
				if (properties->cv_in_note_connected) {
					midiNum = (int)(properties->cv_in_note_value*127.0 + 0.5);
				}
				int velocity = (int)(properties->cv_in_gate_value*127.0 + 0.5);
				if (properties->cv_in_gate_value == 0) {
					note(0, 0, 0);
				}
				cvMidiNum = midiNum;
				note(startIndex, midiNum, velocity);
				gate_value_prev = properties->cv_in_gate_value;
				gate_change = true;
			}
		}
		else if (gate_value_prev != 0.0) {
			note(0, 0, 0);
			gate_value_prev = 0.0;
		}
		if (!gate_change && properties->cv_in_note_connected && properties->cv_in_note_value >= 0) {
			int midiNum = (int)(properties->cv_in_note_value*127.0 + 0.5);
			if (midiNum != cvMidiNum) {
				int startIndex = 0;
				int velocity = 127;
				if (properties->cv_in_gate_connected) {
					velocity = (int)(properties->cv_in_gate_value*127.0 + 0.5);
				}
				cvMidiNum = midiNum;
				note(startIndex, midiNum, velocity);
			}
		}
	}
	if (!polygate_valid && polygate_valid_prev) {
		reset();
	}
	if (!polynote_valid && polynote_valid_prev) {
		reset();
	}
	polygate_valid_prev = polygate_valid;
	polynote_valid_prev = polynote_valid;
}

void dsp_t::processAssignments(void) {
	note_t *iter = head;
	do {
		iter = iter->next;
		if (iter->needsAssignment) {
			iter->needsAssignment = false;
			voiceAssign(iter);
		}
	} while (iter != head);
}

// --- Public ---
dsp_t::dsp_t(data_t *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init),
	nextVoice(0), lastVoice(0), increasing(true), spinner(0.0),
	gate_value_prev(0.0), hold_prev(false), cvMidiNum(0),
	chordMode(false), chord_prev(false), chordRoot(0), mode_prev(0) {
	spinner_pole = new pole_t;
	// notes, doubly linked list
	note_list[0].prev = note_list+NOTE_LIST_SIZE-1;
	for (int i = 0; i < NOTE_LIST_SIZE; i++) {
		note_list[i].startIndex = 0;
		note_list[i].isPressed = false;
		note_list[i].isOn = false;
		note_list[i].midiNum = 60;
		note_list[i].velocity = 0;
		note_list[i].tag = 0;
		note_list[i].needsAssignment = false;
		if (i < NOTE_LIST_SIZE-1) {
			note_list[i].next = note_list+i+1;
			note_list[i+1].prev = note_list+i;
		}
		else {
			note_list[i].next = note_list;
		}
	}
	head = note_list;
	tail = note_list;
	// voices
	for (int i = 0; i < NUM_VOICES; i++) {
		(voices+i)->note = NULL;
		(voices+i)->assignable = false;
		(voices+i)->lastMidiNum = 0;
		(voices+i)->hold = false;
		(voices+i)->sustain = false;
		(voices+i)->steal = false;
	}
	// chord
	for (int i = 0; i < NUM_VOICES; i++) {
		chord[i] = 0;
	}
	// PolyCV
	for (int i = 0; i < NUM_VOICES; i++) {
		cv_out_gate_prev[i] = 0;
		cv_out_note_prev[i] = 0;
	}
	polycv_sender = new PolyCV_sender_t;
	polycv_receiver = new PolyCV_receiver_t;
	polygate_valid_prev = false;
	polynote_valid_prev = false;
}

void dsp_t::reset(void) {
	WriteDebug("Reset\n");
	for (int i = 0; i < NUM_VOICES; i++) {
		(voices+i)->note = NULL;
		(voices+i)->hold = false;
		(voices+i)->sustain = false;
	}
	nextVoice = 0;
}

void dsp_t::init(const dsp_t *const prev) {
	if (prev) {}
}

bool dsp_t::use_note_buffer(void) {
	bool use_buffer = false;
	if (properties->mode == MODE_POLYPHONIC) {
		if (properties->auto_selection == AUTO_SELECTION_MANUAL) {
			if (properties->combination == COMBINATION_UNISON) {
				use_buffer = true;
			}
			if (properties->combination == COMBINATION_QUAD && properties->num_voices <= NUM_VOICES_4) {
				use_buffer = true;
			}
			else if (properties->combination == COMBINATION_DOUBLE && properties->num_voices <= NUM_VOICES_2) {
				use_buffer = true;
			}
			else if (properties->combination == COMBINATION_SINGLE && properties->num_voices == NUM_VOICES_1) {
				use_buffer = true;
			}
		}
		else { // auto - 8 voices
			if (properties->combination == COMBINATION_UNISON) {
				use_buffer = true;
			}
		}
	}
	else { // monophonic
		if (properties->auto_selection == AUTO_SELECTION_MANUAL) {
			if (properties->combination == COMBINATION_UNISON) {
				use_buffer = true;
			}
			if (properties->combination == COMBINATION_QUAD && properties->num_voices <= NUM_VOICES_4) {
				use_buffer = true;
			}
			else if (properties->combination == COMBINATION_DOUBLE && properties->num_voices <= NUM_VOICES_2) {
				use_buffer = true;
			}
			else if (properties->combination == COMBINATION_SINGLE && properties->num_voices == NUM_VOICES_1) {
				use_buffer = true;
			}
		}
		else { // auto - count the voices
			int count = 0;
			if (properties->cv_out_gate_1_connected || properties->cv_out_note_1_connected) {
				count++;
			}
			if (properties->cv_out_gate_2_connected || properties->cv_out_note_2_connected) {
				count++;
			}
			if (properties->cv_out_gate_3_connected || properties->cv_out_note_3_connected) {
				count++;
			}
			if (properties->cv_out_gate_4_connected || properties->cv_out_note_4_connected) {
				count++;
			}
			if (properties->cv_out_gate_5_connected || properties->cv_out_note_5_connected) {
				count++;
			}
			if (properties->cv_out_gate_6_connected || properties->cv_out_note_6_connected) {
				count++;
			}
			if (properties->cv_out_gate_7_connected || properties->cv_out_note_7_connected) {
				count++;
			}
			if (properties->cv_out_gate_8_connected || properties->cv_out_note_8_connected) {
				count++;
			}
			if (properties->combination == COMBINATION_UNISON) {
				use_buffer = true;
			}
			if (properties->combination == COMBINATION_QUAD && count <= 4) {
				use_buffer = true;
			}
			else if (properties->combination == COMBINATION_DOUBLE && count <= 2) {
				use_buffer = true;
			}
			else if (properties->combination == COMBINATION_SINGLE && count == 1) {
				use_buffer = true;
			}
		}
	}
	return use_buffer;
}

void dsp_t::note(int startIndex, int midiNum, int velocity) {
	//WriteDebug("index: %d, midiNum: %d, velocity: %d\n", startIndex, midiNum, velocity);
	if (startIndex > 63) {
		startIndex = 63;
	}
	if (chordMode) {
		for (int i = 0; i < NUM_VOICES; i++) {
			if (chord[i] == 0) {
				continue;
			}
			int chordMidiNum = chord[i] + midiNum - chordRoot;
			if (velocity > 0) {
				// add the note
				note_t *fallback = head;
				while (head->isOn) {
					head = head->next;
					if (head == fallback) {
						break;
					}
				}
				head->isPressed = true;
				head->isOn = true;
				head->midiNum = chordMidiNum;
				head->startIndex = startIndex;
				head->velocity = velocity;
				head->tag = chord[i];
				//voiceAssign(head);
				head->needsAssignment = true;
				head = head->next;
			}
			else if (velocity == 0) {
				// turn off the correct notes
				note_t *iter = note_list->prev;
				do {
					if ((iter->midiNum == chordMidiNum || midiNum == 0) && iter->isOn && iter->tag == chord[i]) {
						iter->isPressed = false;
						voiceUnassign(iter, midiNum == 0);
					}
					iter = iter->prev;
				} while (iter != note_list->prev);
			}
		}
	}
	else {
		if (velocity > 0) {
			// add the note
			note_t *fallback = head;
			while (head->isOn) {
				head = head->next;
				if (head == fallback) {
					break;
				}
			}
			head->isPressed = true;
			head->isOn = true;
			head->midiNum = midiNum;
			head->startIndex = startIndex;
			head->velocity = velocity;
			head->tag = midiNum;
			//voiceAssign(head);
			head->needsAssignment = true;
			head = head->next;
		}
		else if (velocity == 0) {
			// turn off the correct notes
			note_t *iter = head;
			do {
				if (iter->midiNum == midiNum || midiNum == 0) {
					iter->isPressed = false;
					voiceUnassign(iter, midiNum == 0);
				}
				iter = iter->prev;
			} while (iter != head);
			if (use_note_buffer()) {
				// assign an older note
				note_t *fallback = iter = head;
				while (!iter->isPressed || voices[0].note == iter) {
					iter = iter->prev;
					if (iter == fallback) {
						break;
					}
				}
				if (iter->isPressed && voices[0].note != iter) {
					voiceAssign(iter);
				}
			}
		}
	}
}

void dsp_t::transport(double play_position) {
	if (play_position) {}
}	

void dsp_t::process(int batch_size) {
	if (batch_size) {
	}
	// data->tick()
	// Check for new notes
	//while (tail != head) {
	//	tail = tail->next;
	//}
	processInputs();
	processData();
	processAssignments();
	processVoices();
	processLamps();
	processSpinner();
	processOutputs();
}
