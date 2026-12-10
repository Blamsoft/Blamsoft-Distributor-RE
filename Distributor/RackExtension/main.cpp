// Distributor Main
// Copyright 2013 Blamsoft, Inc.
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

enum tagIndex {
    // custom_properties
    instance,
    pitch_bend,
    mod_wheel,
    pressure,
    sustain,
    hold,
    chord,
    freeze,
    octave,
    auto_selection,
    num_voices,
    combination,
    order_selection,
    start_position,
    reassign,
    reset,
    continuous,
    spinner,
    voice_lamp_1,
    voice_lamp_2,
    voice_lamp_3,
    voice_lamp_4,
    voice_lamp_5,
    voice_lamp_6,
    voice_lamp_7,
    voice_lamp_8,
    voice_polarity,
    mode,
    sizeofTags,
};

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance] = (int)propertyTag;
    // Pitch Wheel
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_bend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_bend] = (int)propertyTag;
    // Mod Wheel
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_wheel");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_wheel] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pressure");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pressure] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "sustain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[sustain] = (int)propertyTag;
    // Hold
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "hold");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[hold] = (int)propertyTag;
    // Chord
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "chord");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[chord] = (int)propertyTag;
    // Freeze
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "freeze");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[freeze] = (int)propertyTag;
    // Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[octave] = (int)propertyTag;
    // Voices Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "auto_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[auto_selection] = (int)propertyTag;
    // Number of Voices
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "num_voices");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[num_voices] = (int)propertyTag;
    // Combination
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "combination");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[combination] = (int)propertyTag;
    // Order Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "order_selection");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[order_selection] = (int)propertyTag;
    // Start Position
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "start_position");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[start_position] = (int)propertyTag;
    // Reassign
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "reassign");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[reassign] = (int)propertyTag;
    // Reset
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "reset");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[reset] = (int)propertyTag;
    // Continuous
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "continuous");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[continuous] = (int)propertyTag;
    // Spinner
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "spinner");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[spinner] = (int)propertyTag;
    // Voice 1 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_1] = (int)propertyTag;
    // Voice 2 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_2] = (int)propertyTag;
    // Voice 3 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_3] = (int)propertyTag;
    // Voice 4 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_4] = (int)propertyTag;
    // Voice 5 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_5] = (int)propertyTag;
    // Voice 6 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_6] = (int)propertyTag;
    // Voice 7 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_7] = (int)propertyTag;
    // Voice 8 Lamp
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_lamp_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_lamp_8] = (int)propertyTag;
    // Voice Polarity
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "voice_polarity");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[voice_polarity] = (int)propertyTag;
    // Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mode] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    dsp_t *dsp_prev;
    bool crossfade;
    double crossfade_counter;
    double crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    SetupDebug();
    WriteDebug("CreateNativeObject: %s\n", iOperation);
    instance_t *myInstance = NULL;
    if (*iOperation == 'I' && iParamCount == 0) {
        // instance
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_cur);
        myInstance->crossfade = false;
        WriteDebug("Created instance! myInstance @ %x\n", myInstance);
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
    }
    return myInstance;
}

const char *const bool_names[] = {
    "False",
    "True",
};

const char* const octave_names[] = {
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
};

const char* const auto_selection_names[] = {
    "Manual",
    "Auto",
};

const char* const num_voices_names[] = {
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
};

const char* const combination_names[] = {
    "Single",
    "Double",
    "Quad",
    "Unison",
};

const char* const order_selection_names[] = {
    "Positive",
    "Negative",
    "Positive/Negative",
    "Random",
};

const char* const start_position_names[] = {
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
};

const char* const reassign_names[] = {
    "Off",
    "On",
};

const char* const reset_names[] = {
    "Off",
    "On",
};

const char* const continuous_names[] = {
    "Off",
    "On",
};

const char* const voice_polarity_names[] = {
    "Unipoloar",
    "Bipolar",
};

const char* const mode_names[] = {
    "Monophonic",
    "Polyphonic",
};

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    dsp_t *curDSP = myInstance->dsp_cur;
    dsp_t *prevDSP = myInstance->dsp_prev;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                int velocity = (int)JBox_GetNumber(value);
                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);
                WriteDebug("Note %d, Velocity %d\n", (int)iPropertyDiffs[i].fPropertyTag, velocity);
                continue;
            }
            // update curData
            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance! myInstance @ %x\n", myInstance);
            }
            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                curData->master_tune = (int)JBox_GetNumber(master_tune);
                curData->master_tune_value = 440*(double)pow(2, curData->master_tune/1200.0);
                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
            }
            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
            }
            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance ID!\n");
            }
            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                double play_pos = (double)JBox_GetNumber(value);
                curDSP->transport(play_pos);
            }
            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                curData->tempo = (double)JBox_GetNumber(tempo);
                WriteDebug("Tempo: %f\n", curData->tempo);
            }
            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                curDSP->reset();
            }
            else if (myInstance->tags[pitch_bend] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pitch_bend = iPropertyDiffs[i].fCurrentValue;
                curData->pitch_bend = (double)JBox_GetNumber(pitch_bend);
                WriteDebug("Pitch Wheel: %f\n", curData->pitch_bend);
            }
            else if (myInstance->tags[mod_wheel] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mod_wheel = iPropertyDiffs[i].fCurrentValue;
                curData->mod_wheel = (double)JBox_GetNumber(mod_wheel);
                WriteDebug("Mod Wheel: %f\n", curData->mod_wheel);
            }
            else if (myInstance->tags[pressure] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pressure = iPropertyDiffs[i].fCurrentValue;
                curData->pressure = (double)JBox_GetNumber(pressure);
                WriteDebug("Pressure: %f\n", curData->pressure);
            }
            else if (myInstance->tags[sustain] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value sustain = iPropertyDiffs[i].fCurrentValue;
                curData->sustain = (double)JBox_GetNumber(sustain);
                WriteDebug("Sustain: %f\n", curData->sustain);
            }
            else if (myInstance->tags[hold] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value hold = iPropertyDiffs[i].fCurrentValue;
                curData->hold = JBox_GetBoolean(hold) != 0;
                WriteDebug("Hold: %s\n", bool_names[curData->hold]);
            }
            else if (myInstance->tags[chord] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value chord = iPropertyDiffs[i].fCurrentValue;
                curData->chord = JBox_GetBoolean(chord) != 0;
                WriteDebug("Chord: %s\n", bool_names[curData->chord]);
            }
            else if (myInstance->tags[freeze] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value freeze = iPropertyDiffs[i].fCurrentValue;
                curData->freeze = JBox_GetBoolean(freeze) != 0;
                WriteDebug("Freeze: %s\n", bool_names[curData->freeze]);
            }
            else if (myInstance->tags[octave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value octave = iPropertyDiffs[i].fCurrentValue;
                curData->octave = (int)JBox_GetNumber(octave);
                WriteDebug("Octave: %s\n", octave_names[curData->octave]);
            }
            else if (myInstance->tags[auto_selection] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value auto_selection = iPropertyDiffs[i].fCurrentValue;
                curData->auto_selection = (int)JBox_GetNumber(auto_selection);
                WriteDebug("Voices Mode: %s\n", auto_selection_names[curData->auto_selection]);
            }
            else if (myInstance->tags[num_voices] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value num_voices = iPropertyDiffs[i].fCurrentValue;
                curData->num_voices = (int)JBox_GetNumber(num_voices);
                WriteDebug("Number of Voices: %s\n", num_voices_names[curData->num_voices]);
            }
            else if (myInstance->tags[combination] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value combination = iPropertyDiffs[i].fCurrentValue;
                curData->combination = (int)JBox_GetNumber(combination);
                WriteDebug("Combination: %s\n", combination_names[curData->combination]);
            }
            else if (myInstance->tags[order_selection] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value order_selection = iPropertyDiffs[i].fCurrentValue;
                curData->order_selection = (int)JBox_GetNumber(order_selection);
                WriteDebug("Order Mode: %s\n", order_selection_names[curData->order_selection]);
            }
            else if (myInstance->tags[start_position] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value start_position = iPropertyDiffs[i].fCurrentValue;
                curData->start_position = (int)JBox_GetNumber(start_position);
                WriteDebug("Start Position: %s\n", start_position_names[curData->start_position]);
            }
            else if (myInstance->tags[reassign] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value reassign = iPropertyDiffs[i].fCurrentValue;
                curData->reassign = (int)JBox_GetNumber(reassign);
                WriteDebug("Reassign: %s\n", reassign_names[curData->reassign]);
            }
            else if (myInstance->tags[reset] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value reset = iPropertyDiffs[i].fCurrentValue;
                curData->reset = (int)JBox_GetNumber(reset);
                WriteDebug("Reset: %s\n", reset_names[curData->reset]);
            }
            else if (myInstance->tags[continuous] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value continuous = iPropertyDiffs[i].fCurrentValue;
                curData->continuous = (int)JBox_GetNumber(continuous);
                WriteDebug("Continuous: %s\n", continuous_names[curData->continuous]);
            }
            else if (myInstance->tags[spinner] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_1] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_2] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_3] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_4] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_5] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_6] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_7] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_lamp_8] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[voice_polarity] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value voice_polarity = iPropertyDiffs[i].fCurrentValue;
                curData->voice_polarity = (int)JBox_GetNumber(voice_polarity);
                WriteDebug("Voice Polarity: %s\n", voice_polarity_names[curData->voice_polarity]);
            }
            else if (myInstance->tags[mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mode = iPropertyDiffs[i].fCurrentValue;
                curData->mode = (int)JBox_GetNumber(mode);
                WriteDebug("Mode: %s\n", mode_names[curData->mode]);
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_value = (double)JBox_GetNumber(cv_in_gate_value);
                    if (curData->cv_in_gate_value > 1.0) curData->cv_in_gate_value = 1.0;
                    if (curData->cv_in_gate_value < -1.0) curData->cv_in_gate_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_value = (double)JBox_GetNumber(cv_in_note_value);
                    if (curData->cv_in_note_value > 1.0) curData->cv_in_note_value = 1.0;
                    if (curData->cv_in_note_value < -1.0) curData->cv_in_note_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_value = (double)JBox_GetNumber(cv_in_pitch_value);
                    if (curData->cv_in_pitch_value > 1.0) curData->cv_in_pitch_value = 1.0;
                    if (curData->cv_in_pitch_value < -1.0) curData->cv_in_pitch_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_value = (double)JBox_GetNumber(cv_in_mw_value);
                    if (curData->cv_in_mw_value > 1.0) curData->cv_in_mw_value = 1.0;
                    if (curData->cv_in_mw_value < -1.0) curData->cv_in_mw_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pressure");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pressure_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pressure_value = (double)JBox_GetNumber(cv_in_pressure_value);
                    if (curData->cv_in_pressure_value > 1.0) curData->cv_in_pressure_value = 1.0;
                    if (curData->cv_in_pressure_value < -1.0) curData->cv_in_pressure_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sustain");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sustain_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sustain_value = (double)JBox_GetNumber(cv_in_sustain_value);
                    if (curData->cv_in_sustain_value > 1.0) curData->cv_in_sustain_value = 1.0;
                    if (curData->cv_in_sustain_value < -1.0) curData->cv_in_sustain_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_voice");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_voice_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_voice_value = (double)JBox_GetNumber(cv_in_voice_value);
                    if (curData->cv_in_voice_value > 1.0) curData->cv_in_voice_value = 1.0;
                    if (curData->cv_in_voice_value < -1.0) curData->cv_in_voice_value = -1.0;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_connected = JBox_GetBoolean(cv_in_gate_connected) != 0;
                    WriteDebug("CV Input Gate Connected: %s\n", bool_names[curData->cv_in_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_connected = JBox_GetBoolean(cv_in_note_connected) != 0;
                    WriteDebug("CV Input Note Connected: %s\n", bool_names[curData->cv_in_note_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_connected = JBox_GetBoolean(cv_in_pitch_connected) != 0;
                    WriteDebug("CV Input Pitch Connected: %s\n", bool_names[curData->cv_in_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_connected = JBox_GetBoolean(cv_in_mw_connected) != 0;
                    WriteDebug("CV Input MW Connected: %s\n", bool_names[curData->cv_in_mw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pressure");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pressure_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pressure_connected = JBox_GetBoolean(cv_in_pressure_connected) != 0;
                    WriteDebug("CV Input Pressure Connected: %s\n", bool_names[curData->cv_in_pressure_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sustain");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sustain_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sustain_connected = JBox_GetBoolean(cv_in_sustain_connected) != 0;
                    WriteDebug("CV Input Sustain Connected: %s\n", bool_names[curData->cv_in_sustain_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_voice");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_voice_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_voice_connected = JBox_GetBoolean(cv_in_voice_connected) != 0;
                    WriteDebug("CV Input Voice Connected: %s\n", bool_names[curData->cv_in_voice_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Sustain Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Sustain Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Sustain Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Sustain Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Sustain Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Sustain Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Sustain Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Pitch Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 MW Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Pressure Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Sustain Value!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_1_connected = JBox_GetBoolean(cv_out_gate_1_connected) != 0;
                    WriteDebug("CV Output Voice 1 Gate Connected: %s\n", bool_names[curData->cv_out_gate_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_1_connected = JBox_GetBoolean(cv_out_note_1_connected) != 0;
                    WriteDebug("CV Output Voice 1 Note Connected: %s\n", bool_names[curData->cv_out_note_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_1_connected = JBox_GetBoolean(cv_out_pitch_1_connected) != 0;
                    WriteDebug("CV Output Voice 1 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_1_connected = JBox_GetBoolean(cv_out_mw_1_connected) != 0;
                    WriteDebug("CV Output Voice 1 MW Connected: %s\n", bool_names[curData->cv_out_mw_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_1_connected = JBox_GetBoolean(cv_out_pressure_1_connected) != 0;
                    WriteDebug("CV Output Voice 1 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_1_connected = JBox_GetBoolean(cv_out_sustain_1_connected) != 0;
                    WriteDebug("CV Output Voice 1 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_2_connected = JBox_GetBoolean(cv_out_gate_2_connected) != 0;
                    WriteDebug("CV Output Voice 2 Gate Connected: %s\n", bool_names[curData->cv_out_gate_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_2_connected = JBox_GetBoolean(cv_out_note_2_connected) != 0;
                    WriteDebug("CV Output Voice 2 Note Connected: %s\n", bool_names[curData->cv_out_note_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_2_connected = JBox_GetBoolean(cv_out_pitch_2_connected) != 0;
                    WriteDebug("CV Output Voice 2 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_2_connected = JBox_GetBoolean(cv_out_mw_2_connected) != 0;
                    WriteDebug("CV Output Voice 2 MW Connected: %s\n", bool_names[curData->cv_out_mw_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_2_connected = JBox_GetBoolean(cv_out_pressure_2_connected) != 0;
                    WriteDebug("CV Output Voice 2 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_2_connected = JBox_GetBoolean(cv_out_sustain_2_connected) != 0;
                    WriteDebug("CV Output Voice 2 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_3_connected = JBox_GetBoolean(cv_out_gate_3_connected) != 0;
                    WriteDebug("CV Output Voice 3 Gate Connected: %s\n", bool_names[curData->cv_out_gate_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_3_connected = JBox_GetBoolean(cv_out_note_3_connected) != 0;
                    WriteDebug("CV Output Voice 3 Note Connected: %s\n", bool_names[curData->cv_out_note_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_3_connected = JBox_GetBoolean(cv_out_pitch_3_connected) != 0;
                    WriteDebug("CV Output Voice 3 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_3_connected = JBox_GetBoolean(cv_out_mw_3_connected) != 0;
                    WriteDebug("CV Output Voice 3 MW Connected: %s\n", bool_names[curData->cv_out_mw_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_3_connected = JBox_GetBoolean(cv_out_pressure_3_connected) != 0;
                    WriteDebug("CV Output Voice 3 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_3_connected = JBox_GetBoolean(cv_out_sustain_3_connected) != 0;
                    WriteDebug("CV Output Voice 3 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_4_connected = JBox_GetBoolean(cv_out_gate_4_connected) != 0;
                    WriteDebug("CV Output Voice 4 Gate Connected: %s\n", bool_names[curData->cv_out_gate_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_4_connected = JBox_GetBoolean(cv_out_note_4_connected) != 0;
                    WriteDebug("CV Output Voice 4 Note Connected: %s\n", bool_names[curData->cv_out_note_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_4_connected = JBox_GetBoolean(cv_out_pitch_4_connected) != 0;
                    WriteDebug("CV Output Voice 4 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_4_connected = JBox_GetBoolean(cv_out_mw_4_connected) != 0;
                    WriteDebug("CV Output Voice 4 MW Connected: %s\n", bool_names[curData->cv_out_mw_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_4_connected = JBox_GetBoolean(cv_out_pressure_4_connected) != 0;
                    WriteDebug("CV Output Voice 4 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_4_connected = JBox_GetBoolean(cv_out_sustain_4_connected) != 0;
                    WriteDebug("CV Output Voice 4 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_5_connected = JBox_GetBoolean(cv_out_gate_5_connected) != 0;
                    WriteDebug("CV Output Voice 5 Gate Connected: %s\n", bool_names[curData->cv_out_gate_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_5_connected = JBox_GetBoolean(cv_out_note_5_connected) != 0;
                    WriteDebug("CV Output Voice 5 Note Connected: %s\n", bool_names[curData->cv_out_note_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_5_connected = JBox_GetBoolean(cv_out_pitch_5_connected) != 0;
                    WriteDebug("CV Output Voice 5 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_5_connected = JBox_GetBoolean(cv_out_mw_5_connected) != 0;
                    WriteDebug("CV Output Voice 5 MW Connected: %s\n", bool_names[curData->cv_out_mw_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_5_connected = JBox_GetBoolean(cv_out_pressure_5_connected) != 0;
                    WriteDebug("CV Output Voice 5 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_5_connected = JBox_GetBoolean(cv_out_sustain_5_connected) != 0;
                    WriteDebug("CV Output Voice 5 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_6_connected = JBox_GetBoolean(cv_out_gate_6_connected) != 0;
                    WriteDebug("CV Output Voice 6 Gate Connected: %s\n", bool_names[curData->cv_out_gate_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_6_connected = JBox_GetBoolean(cv_out_note_6_connected) != 0;
                    WriteDebug("CV Output Voice 6 Note Connected: %s\n", bool_names[curData->cv_out_note_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_6_connected = JBox_GetBoolean(cv_out_pitch_6_connected) != 0;
                    WriteDebug("CV Output Voice 6 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_6_connected = JBox_GetBoolean(cv_out_mw_6_connected) != 0;
                    WriteDebug("CV Output Voice 6 MW Connected: %s\n", bool_names[curData->cv_out_mw_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_6_connected = JBox_GetBoolean(cv_out_pressure_6_connected) != 0;
                    WriteDebug("CV Output Voice 6 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_6_connected = JBox_GetBoolean(cv_out_sustain_6_connected) != 0;
                    WriteDebug("CV Output Voice 6 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_7_connected = JBox_GetBoolean(cv_out_gate_7_connected) != 0;
                    WriteDebug("CV Output Voice 7 Gate Connected: %s\n", bool_names[curData->cv_out_gate_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_7_connected = JBox_GetBoolean(cv_out_note_7_connected) != 0;
                    WriteDebug("CV Output Voice 7 Note Connected: %s\n", bool_names[curData->cv_out_note_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_7_connected = JBox_GetBoolean(cv_out_pitch_7_connected) != 0;
                    WriteDebug("CV Output Voice 7 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_7_connected = JBox_GetBoolean(cv_out_mw_7_connected) != 0;
                    WriteDebug("CV Output Voice 7 MW Connected: %s\n", bool_names[curData->cv_out_mw_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_7_connected = JBox_GetBoolean(cv_out_pressure_7_connected) != 0;
                    WriteDebug("CV Output Voice 7 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_7_connected = JBox_GetBoolean(cv_out_sustain_7_connected) != 0;
                    WriteDebug("CV Output Voice 7 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_8_connected = JBox_GetBoolean(cv_out_gate_8_connected) != 0;
                    WriteDebug("CV Output Voice 8 Gate Connected: %s\n", bool_names[curData->cv_out_gate_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_8_connected = JBox_GetBoolean(cv_out_note_8_connected) != 0;
                    WriteDebug("CV Output Voice 8 Note Connected: %s\n", bool_names[curData->cv_out_note_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pitch_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pitch_8_connected = JBox_GetBoolean(cv_out_pitch_8_connected) != 0;
                    WriteDebug("CV Output Voice 8 Pitch Connected: %s\n", bool_names[curData->cv_out_pitch_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mw_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mw_8_connected = JBox_GetBoolean(cv_out_mw_8_connected) != 0;
                    WriteDebug("CV Output Voice 8 MW Connected: %s\n", bool_names[curData->cv_out_mw_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_pressure_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_pressure_8_connected = JBox_GetBoolean(cv_out_pressure_8_connected) != 0;
                    WriteDebug("CV Output Voice 8 Pressure Connected: %s\n", bool_names[curData->cv_out_pressure_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_sustain_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_sustain_8_connected = JBox_GetBoolean(cv_out_sustain_8_connected) != 0;
                    WriteDebug("CV Output Voice 8 Sustain Connected: %s\n", bool_names[curData->cv_out_sustain_8_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 1 Sustain DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 2 Sustain DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 3 Sustain DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 4 Sustain DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 5 Sustain DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 6 Sustain DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 7 Sustain DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Pitch DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 MW DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Pressure DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Voice 8 Sustain DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
    }
    curData->pitch_bend_with_cv = curData->pitch_bend;
    curData->mod_wheel_with_cv = curData->mod_wheel;
    curData->pressure_with_cv = curData->pressure;
    curData->sustain_with_cv = curData->sustain;
    // Apply CV In
    if (curData->cv_in_pitch_connected) {
        if (curData->cv_in_pitch_value > 0) {
            curData->pitch_bend_with_cv += curData->cv_in_pitch_value*(1 - curData->pitch_bend_with_cv);
        }
        else {
            curData->pitch_bend_with_cv += curData->cv_in_pitch_value*curData->pitch_bend_with_cv;
        }
    }
    if (curData->cv_in_mw_connected) {
        if (curData->cv_in_mw_value > 0) {
            curData->mod_wheel_with_cv += curData->cv_in_mw_value*(1 - curData->mod_wheel_with_cv);
        }
        else {
            curData->mod_wheel_with_cv += curData->cv_in_mw_value*curData->mod_wheel_with_cv;
        }
    }
    if (curData->cv_in_pressure_connected) {
        if (curData->cv_in_pressure_value > 0) {
            curData->pressure_with_cv += curData->cv_in_pressure_value*(1 - curData->pressure_with_cv);
        }
        else {
            curData->pressure_with_cv += curData->cv_in_pressure_value*curData->pressure_with_cv;
        }
    }
    if (curData->cv_in_sustain_connected) {
        if (curData->cv_in_sustain_value > 0) {
            curData->sustain_with_cv += curData->cv_in_sustain_value*(1 - curData->sustain_with_cv);
        }
        else {
            curData->sustain_with_cv += curData->cv_in_sustain_value*curData->sustain_with_cv;
        }
    }
    // Unfiltered Values
    // Get Buffer Data
    // DSP Processing
    curDSP->process(BATCH_SIZE);
    if (myInstance->crossfade) {
        // cross fade
        prevDSP->process(BATCH_SIZE);
        for (int i = 0; i < BATCH_SIZE; i++) {
            if (myInstance->crossfade_counter < curData->system_sample_rate) {
                myInstance->crossfade_counter += myInstance->crossfade_increment;
            }
        }
        if (myInstance->crossfade_counter >= curData->system_sample_rate) {
            myInstance->crossfade = false;
        }
    }
    // Silence Detection
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->spinner != prevOutputs->spinner) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->spinner > 1) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[spinner], 1);
        }
        else if (curOutputs->spinner < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[spinner], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[spinner], curOutputs->spinner);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_1 != prevOutputs->voice_lamp_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_1 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_1], 10);
        }
        else if (curOutputs->voice_lamp_1 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_1], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_1], curOutputs->voice_lamp_1);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_2 != prevOutputs->voice_lamp_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_2 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_2], 10);
        }
        else if (curOutputs->voice_lamp_2 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_2], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_2], curOutputs->voice_lamp_2);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_3 != prevOutputs->voice_lamp_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_3 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_3], 10);
        }
        else if (curOutputs->voice_lamp_3 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_3], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_3], curOutputs->voice_lamp_3);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_4 != prevOutputs->voice_lamp_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_4 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_4], 10);
        }
        else if (curOutputs->voice_lamp_4 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_4], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_4], curOutputs->voice_lamp_4);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_5 != prevOutputs->voice_lamp_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_5 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_5], 10);
        }
        else if (curOutputs->voice_lamp_5 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_5], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_5], curOutputs->voice_lamp_5);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_6 != prevOutputs->voice_lamp_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_6 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_6], 10);
        }
        else if (curOutputs->voice_lamp_6 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_6], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_6], curOutputs->voice_lamp_6);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_7 != prevOutputs->voice_lamp_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_7 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_7], 10);
        }
        else if (curOutputs->voice_lamp_7 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_7], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_7], curOutputs->voice_lamp_7);
        }
        outDiff = true;
    }
    if (curOutputs->voice_lamp_8 != prevOutputs->voice_lamp_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->voice_lamp_8 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_8], 10);
        }
        else if (curOutputs->voice_lamp_8 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_8], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[voice_lamp_8], curOutputs->voice_lamp_8);
        }
        outDiff = true;
    }
    // Write CV Output
    if (curOutputs->cv_out_gate_1 != prevOutputs->cv_out_gate_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_1 != prevOutputs->cv_out_note_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_1 != prevOutputs->cv_out_pitch_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_1 != prevOutputs->cv_out_mw_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_1 != prevOutputs->cv_out_pressure_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_1 != prevOutputs->cv_out_sustain_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_gate_2 != prevOutputs->cv_out_gate_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_2 != prevOutputs->cv_out_note_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_2 != prevOutputs->cv_out_pitch_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_2 != prevOutputs->cv_out_mw_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_2 != prevOutputs->cv_out_pressure_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_2 != prevOutputs->cv_out_sustain_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_gate_3 != prevOutputs->cv_out_gate_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_3);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_3 != prevOutputs->cv_out_note_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_3);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_3 != prevOutputs->cv_out_pitch_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_3);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_3 != prevOutputs->cv_out_mw_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_3);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_3 != prevOutputs->cv_out_pressure_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_3);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_3 != prevOutputs->cv_out_sustain_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_3);
        outDiff = true;
    }
    if (curOutputs->cv_out_gate_4 != prevOutputs->cv_out_gate_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_4);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_4 != prevOutputs->cv_out_note_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_4);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_4 != prevOutputs->cv_out_pitch_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_4");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_4);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_4 != prevOutputs->cv_out_mw_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_4");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_4);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_4 != prevOutputs->cv_out_pressure_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_4");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_4);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_4 != prevOutputs->cv_out_sustain_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_4");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_4);
        outDiff = true;
    }
    if (curOutputs->cv_out_gate_5 != prevOutputs->cv_out_gate_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_5);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_5 != prevOutputs->cv_out_note_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_5);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_5 != prevOutputs->cv_out_pitch_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_5");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_5);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_5 != prevOutputs->cv_out_mw_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_5");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_5);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_5 != prevOutputs->cv_out_pressure_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_5");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_5);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_5 != prevOutputs->cv_out_sustain_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_5");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_5);
        outDiff = true;
    }
    if (curOutputs->cv_out_gate_6 != prevOutputs->cv_out_gate_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_6);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_6 != prevOutputs->cv_out_note_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_6);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_6 != prevOutputs->cv_out_pitch_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_6");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_6);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_6 != prevOutputs->cv_out_mw_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_6");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_6);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_6 != prevOutputs->cv_out_pressure_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_6");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_6);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_6 != prevOutputs->cv_out_sustain_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_6");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_6);
        outDiff = true;
    }
    if (curOutputs->cv_out_gate_7 != prevOutputs->cv_out_gate_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_7);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_7 != prevOutputs->cv_out_note_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_7);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_7 != prevOutputs->cv_out_pitch_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_7");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_7);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_7 != prevOutputs->cv_out_mw_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_7");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_7);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_7 != prevOutputs->cv_out_pressure_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_7");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_7);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_7 != prevOutputs->cv_out_sustain_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_7");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_7);
        outDiff = true;
    }
    if (curOutputs->cv_out_gate_8 != prevOutputs->cv_out_gate_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_8);
        outDiff = true;
    }
    if (curOutputs->cv_out_note_8 != prevOutputs->cv_out_note_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_8);
        outDiff = true;
    }
    if (curOutputs->cv_out_pitch_8 != prevOutputs->cv_out_pitch_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pitch_8");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pitch_8);
        outDiff = true;
    }
    if (curOutputs->cv_out_mw_8 != prevOutputs->cv_out_mw_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mw_8");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mw_8);
        outDiff = true;
    }
    if (curOutputs->cv_out_pressure_8 != prevOutputs->cv_out_pressure_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_pressure_8");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_pressure_8);
        outDiff = true;
    }
    if (curOutputs->cv_out_sustain_8 != prevOutputs->cv_out_sustain_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_sustain_8");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_sustain_8);
        outDiff = true;
    }
    if (outDiff) {
        // Update previous outputs
        prevOutputs->copy(curOutputs);
    }
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
    myInstance->dsp_prev = prevDSP;
}


