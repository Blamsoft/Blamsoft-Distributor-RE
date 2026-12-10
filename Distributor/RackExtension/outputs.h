// Distributor Outputs
// Copyright 2013 Blamsoft, Inc.
class outputs_t {
public:
    // custom_properties
    double spinner;
    int voice_lamp_1;
    int voice_lamp_2;
    int voice_lamp_3;
    int voice_lamp_4;
    int voice_lamp_5;
    int voice_lamp_6;
    int voice_lamp_7;
    int voice_lamp_8;
    // cv out values
    double cv_out_gate_1;
    double cv_out_note_1;
    double cv_out_pitch_1;
    double cv_out_mw_1;
    double cv_out_pressure_1;
    double cv_out_sustain_1;
    double cv_out_gate_2;
    double cv_out_note_2;
    double cv_out_pitch_2;
    double cv_out_mw_2;
    double cv_out_pressure_2;
    double cv_out_sustain_2;
    double cv_out_gate_3;
    double cv_out_note_3;
    double cv_out_pitch_3;
    double cv_out_mw_3;
    double cv_out_pressure_3;
    double cv_out_sustain_3;
    double cv_out_gate_4;
    double cv_out_note_4;
    double cv_out_pitch_4;
    double cv_out_mw_4;
    double cv_out_pressure_4;
    double cv_out_sustain_4;
    double cv_out_gate_5;
    double cv_out_note_5;
    double cv_out_pitch_5;
    double cv_out_mw_5;
    double cv_out_pressure_5;
    double cv_out_sustain_5;
    double cv_out_gate_6;
    double cv_out_note_6;
    double cv_out_pitch_6;
    double cv_out_mw_6;
    double cv_out_pressure_6;
    double cv_out_sustain_6;
    double cv_out_gate_7;
    double cv_out_note_7;
    double cv_out_pitch_7;
    double cv_out_mw_7;
    double cv_out_pressure_7;
    double cv_out_sustain_7;
    double cv_out_gate_8;
    double cv_out_note_8;
    double cv_out_pitch_8;
    double cv_out_mw_8;
    double cv_out_pressure_8;
    double cv_out_sustain_8;
    // constructor
    outputs_t(void) :
        spinner(0.0),
        voice_lamp_1(0),
        voice_lamp_2(0),
        voice_lamp_3(0),
        voice_lamp_4(0),
        voice_lamp_5(0),
        voice_lamp_6(0),
        voice_lamp_7(0),
        voice_lamp_8(0),
        cv_out_gate_1(0.0),
        cv_out_note_1(0.0),
        cv_out_pitch_1(0.0),
        cv_out_mw_1(0.0),
        cv_out_pressure_1(0.0),
        cv_out_sustain_1(0.0),
        cv_out_gate_2(0.0),
        cv_out_note_2(0.0),
        cv_out_pitch_2(0.0),
        cv_out_mw_2(0.0),
        cv_out_pressure_2(0.0),
        cv_out_sustain_2(0.0),
        cv_out_gate_3(0.0),
        cv_out_note_3(0.0),
        cv_out_pitch_3(0.0),
        cv_out_mw_3(0.0),
        cv_out_pressure_3(0.0),
        cv_out_sustain_3(0.0),
        cv_out_gate_4(0.0),
        cv_out_note_4(0.0),
        cv_out_pitch_4(0.0),
        cv_out_mw_4(0.0),
        cv_out_pressure_4(0.0),
        cv_out_sustain_4(0.0),
        cv_out_gate_5(0.0),
        cv_out_note_5(0.0),
        cv_out_pitch_5(0.0),
        cv_out_mw_5(0.0),
        cv_out_pressure_5(0.0),
        cv_out_sustain_5(0.0),
        cv_out_gate_6(0.0),
        cv_out_note_6(0.0),
        cv_out_pitch_6(0.0),
        cv_out_mw_6(0.0),
        cv_out_pressure_6(0.0),
        cv_out_sustain_6(0.0),
        cv_out_gate_7(0.0),
        cv_out_note_7(0.0),
        cv_out_pitch_7(0.0),
        cv_out_mw_7(0.0),
        cv_out_pressure_7(0.0),
        cv_out_sustain_7(0.0),
        cv_out_gate_8(0.0),
        cv_out_note_8(0.0),
        cv_out_pitch_8(0.0),
        cv_out_mw_8(0.0),
        cv_out_pressure_8(0.0),
        cv_out_sustain_8(0.0)
    {}
    // copy
    void copy(outputs_t *newData) {
        spinner = newData->spinner;
        voice_lamp_1 = newData->voice_lamp_1;
        voice_lamp_2 = newData->voice_lamp_2;
        voice_lamp_3 = newData->voice_lamp_3;
        voice_lamp_4 = newData->voice_lamp_4;
        voice_lamp_5 = newData->voice_lamp_5;
        voice_lamp_6 = newData->voice_lamp_6;
        voice_lamp_7 = newData->voice_lamp_7;
        voice_lamp_8 = newData->voice_lamp_8;
        cv_out_gate_1 = newData->cv_out_gate_1;
        cv_out_note_1 = newData->cv_out_note_1;
        cv_out_pitch_1 = newData->cv_out_pitch_1;
        cv_out_mw_1 = newData->cv_out_mw_1;
        cv_out_pressure_1 = newData->cv_out_pressure_1;
        cv_out_sustain_1 = newData->cv_out_sustain_1;
        cv_out_gate_2 = newData->cv_out_gate_2;
        cv_out_note_2 = newData->cv_out_note_2;
        cv_out_pitch_2 = newData->cv_out_pitch_2;
        cv_out_mw_2 = newData->cv_out_mw_2;
        cv_out_pressure_2 = newData->cv_out_pressure_2;
        cv_out_sustain_2 = newData->cv_out_sustain_2;
        cv_out_gate_3 = newData->cv_out_gate_3;
        cv_out_note_3 = newData->cv_out_note_3;
        cv_out_pitch_3 = newData->cv_out_pitch_3;
        cv_out_mw_3 = newData->cv_out_mw_3;
        cv_out_pressure_3 = newData->cv_out_pressure_3;
        cv_out_sustain_3 = newData->cv_out_sustain_3;
        cv_out_gate_4 = newData->cv_out_gate_4;
        cv_out_note_4 = newData->cv_out_note_4;
        cv_out_pitch_4 = newData->cv_out_pitch_4;
        cv_out_mw_4 = newData->cv_out_mw_4;
        cv_out_pressure_4 = newData->cv_out_pressure_4;
        cv_out_sustain_4 = newData->cv_out_sustain_4;
        cv_out_gate_5 = newData->cv_out_gate_5;
        cv_out_note_5 = newData->cv_out_note_5;
        cv_out_pitch_5 = newData->cv_out_pitch_5;
        cv_out_mw_5 = newData->cv_out_mw_5;
        cv_out_pressure_5 = newData->cv_out_pressure_5;
        cv_out_sustain_5 = newData->cv_out_sustain_5;
        cv_out_gate_6 = newData->cv_out_gate_6;
        cv_out_note_6 = newData->cv_out_note_6;
        cv_out_pitch_6 = newData->cv_out_pitch_6;
        cv_out_mw_6 = newData->cv_out_mw_6;
        cv_out_pressure_6 = newData->cv_out_pressure_6;
        cv_out_sustain_6 = newData->cv_out_sustain_6;
        cv_out_gate_7 = newData->cv_out_gate_7;
        cv_out_note_7 = newData->cv_out_note_7;
        cv_out_pitch_7 = newData->cv_out_pitch_7;
        cv_out_mw_7 = newData->cv_out_mw_7;
        cv_out_pressure_7 = newData->cv_out_pressure_7;
        cv_out_sustain_7 = newData->cv_out_sustain_7;
        cv_out_gate_8 = newData->cv_out_gate_8;
        cv_out_note_8 = newData->cv_out_note_8;
        cv_out_pitch_8 = newData->cv_out_pitch_8;
        cv_out_mw_8 = newData->cv_out_mw_8;
        cv_out_pressure_8 = newData->cv_out_pressure_8;
        cv_out_sustain_8 = newData->cv_out_sustain_8;
    }
};


