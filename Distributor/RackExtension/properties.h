// Distributor Properties
// Copyright 2013 Blamsoft, Inc.
#define OCTAVE_MIN 0
#define OCTAVE_MAX 7
#define OCTAVE_1 0
#define OCTAVE_2 1
#define OCTAVE_3 2
#define OCTAVE_4 3
#define OCTAVE_5 4
#define OCTAVE_6 5
#define OCTAVE_7 6
#define OCTAVE_8 7
#define AUTO_SELECTION_MIN 0
#define AUTO_SELECTION_MAX 1
#define AUTO_SELECTION_MANUAL 0
#define AUTO_SELECTION_AUTO 1
#define NUM_VOICES_MIN 0
#define NUM_VOICES_MAX 7
#define NUM_VOICES_1 0
#define NUM_VOICES_2 1
#define NUM_VOICES_3 2
#define NUM_VOICES_4 3
#define NUM_VOICES_5 4
#define NUM_VOICES_6 5
#define NUM_VOICES_7 6
#define NUM_VOICES_8 7
#define COMBINATION_MIN 0
#define COMBINATION_MAX 3
#define COMBINATION_SINGLE 0
#define COMBINATION_DOUBLE 1
#define COMBINATION_QUAD 2
#define COMBINATION_UNISON 3
#define ORDER_SELECTION_MIN 0
#define ORDER_SELECTION_MAX 3
#define ORDER_SELECTION_POSITIVE 0
#define ORDER_SELECTION_NEGATIVE 1
#define ORDER_SELECTION_POSITIVE_NEGATIVE 2
#define ORDER_SELECTION_RANDOM 3
#define START_POSITION_MIN 0
#define START_POSITION_MAX 7
#define START_POSITION_1 0
#define START_POSITION_2 1
#define START_POSITION_3 2
#define START_POSITION_4 3
#define START_POSITION_5 4
#define START_POSITION_6 5
#define START_POSITION_7 6
#define START_POSITION_8 7
#define REASSIGN_MIN 0
#define REASSIGN_MAX 1
#define REASSIGN_OFF 0
#define REASSIGN_ON 1
#define RESET_MIN 0
#define RESET_MAX 1
#define RESET_OFF 0
#define RESET_ON 1
#define CONTINUOUS_MIN 0
#define CONTINUOUS_MAX 1
#define CONTINUOUS_OFF 0
#define CONTINUOUS_ON 1
#define VOICE_POLARITY_MIN 0
#define VOICE_POLARITY_MAX 1
#define VOICE_POLARITY_UNIPOLOAR 0
#define VOICE_POLARITY_BIPOLAR 1
#define MODE_MIN 0
#define MODE_MAX 1
#define MODE_MONOPHONIC 0
#define MODE_POLYPHONIC 1

class data_t {
private:
    int counter;
public:
    // environment
    int master_tune;
    double master_tune_value;
    int system_sample_rate;
    // transport
    double tempo;
    // custom_properties
    double pitch_bend;
    double mod_wheel;
    double pressure;
    double sustain;
    bool hold;
    bool chord;
    bool freeze;
    int octave;
    int auto_selection;
    int num_voices;
    int combination;
    int order_selection;
    int start_position;
    int reassign;
    int reset;
    int continuous;
    int voice_polarity;
    int mode;
    // connections
    bool cv_in_gate_connected;
    bool cv_in_note_connected;
    bool cv_in_pitch_connected;
    bool cv_in_mw_connected;
    bool cv_in_pressure_connected;
    bool cv_in_sustain_connected;
    bool cv_in_voice_connected;
    bool cv_out_gate_1_connected;
    bool cv_out_note_1_connected;
    bool cv_out_pitch_1_connected;
    bool cv_out_mw_1_connected;
    bool cv_out_pressure_1_connected;
    bool cv_out_sustain_1_connected;
    bool cv_out_gate_2_connected;
    bool cv_out_note_2_connected;
    bool cv_out_pitch_2_connected;
    bool cv_out_mw_2_connected;
    bool cv_out_pressure_2_connected;
    bool cv_out_sustain_2_connected;
    bool cv_out_gate_3_connected;
    bool cv_out_note_3_connected;
    bool cv_out_pitch_3_connected;
    bool cv_out_mw_3_connected;
    bool cv_out_pressure_3_connected;
    bool cv_out_sustain_3_connected;
    bool cv_out_gate_4_connected;
    bool cv_out_note_4_connected;
    bool cv_out_pitch_4_connected;
    bool cv_out_mw_4_connected;
    bool cv_out_pressure_4_connected;
    bool cv_out_sustain_4_connected;
    bool cv_out_gate_5_connected;
    bool cv_out_note_5_connected;
    bool cv_out_pitch_5_connected;
    bool cv_out_mw_5_connected;
    bool cv_out_pressure_5_connected;
    bool cv_out_sustain_5_connected;
    bool cv_out_gate_6_connected;
    bool cv_out_note_6_connected;
    bool cv_out_pitch_6_connected;
    bool cv_out_mw_6_connected;
    bool cv_out_pressure_6_connected;
    bool cv_out_sustain_6_connected;
    bool cv_out_gate_7_connected;
    bool cv_out_note_7_connected;
    bool cv_out_pitch_7_connected;
    bool cv_out_mw_7_connected;
    bool cv_out_pressure_7_connected;
    bool cv_out_sustain_7_connected;
    bool cv_out_gate_8_connected;
    bool cv_out_note_8_connected;
    bool cv_out_pitch_8_connected;
    bool cv_out_mw_8_connected;
    bool cv_out_pressure_8_connected;
    bool cv_out_sustain_8_connected;
    // cv in values
    double cv_in_gate_value;
    double cv_in_note_value;
    double cv_in_pitch_value;
    double cv_in_mw_value;
    double cv_in_pressure_value;
    double cv_in_sustain_value;
    double cv_in_voice_value;
    // processed values
    double pitch_bend_with_cv;
    double mod_wheel_with_cv;
    double pressure_with_cv;
    double sustain_with_cv;
    // constructor
    data_t(void) :
        counter(0),
        // environment
        master_tune(0),
        master_tune_value(0.0),
        system_sample_rate(44100),
        // transport
        tempo(128.0),
        // custom_properties
        pitch_bend(0.0),
        mod_wheel(0.0),
        pressure(0.0),
        sustain(0.0),
        hold(false),
        chord(false),
        freeze(false),
        octave(0),
        auto_selection(0),
        num_voices(0),
        combination(0),
        order_selection(0),
        start_position(0),
        reassign(0),
        reset(0),
        continuous(0),
        voice_polarity(0),
        mode(0),
        // connections
        cv_in_gate_connected(false),
        cv_in_note_connected(false),
        cv_in_pitch_connected(false),
        cv_in_mw_connected(false),
        cv_in_pressure_connected(false),
        cv_in_sustain_connected(false),
        cv_in_voice_connected(false),
        cv_out_gate_1_connected(false),
        cv_out_note_1_connected(false),
        cv_out_pitch_1_connected(false),
        cv_out_mw_1_connected(false),
        cv_out_pressure_1_connected(false),
        cv_out_sustain_1_connected(false),
        cv_out_gate_2_connected(false),
        cv_out_note_2_connected(false),
        cv_out_pitch_2_connected(false),
        cv_out_mw_2_connected(false),
        cv_out_pressure_2_connected(false),
        cv_out_sustain_2_connected(false),
        cv_out_gate_3_connected(false),
        cv_out_note_3_connected(false),
        cv_out_pitch_3_connected(false),
        cv_out_mw_3_connected(false),
        cv_out_pressure_3_connected(false),
        cv_out_sustain_3_connected(false),
        cv_out_gate_4_connected(false),
        cv_out_note_4_connected(false),
        cv_out_pitch_4_connected(false),
        cv_out_mw_4_connected(false),
        cv_out_pressure_4_connected(false),
        cv_out_sustain_4_connected(false),
        cv_out_gate_5_connected(false),
        cv_out_note_5_connected(false),
        cv_out_pitch_5_connected(false),
        cv_out_mw_5_connected(false),
        cv_out_pressure_5_connected(false),
        cv_out_sustain_5_connected(false),
        cv_out_gate_6_connected(false),
        cv_out_note_6_connected(false),
        cv_out_pitch_6_connected(false),
        cv_out_mw_6_connected(false),
        cv_out_pressure_6_connected(false),
        cv_out_sustain_6_connected(false),
        cv_out_gate_7_connected(false),
        cv_out_note_7_connected(false),
        cv_out_pitch_7_connected(false),
        cv_out_mw_7_connected(false),
        cv_out_pressure_7_connected(false),
        cv_out_sustain_7_connected(false),
        cv_out_gate_8_connected(false),
        cv_out_note_8_connected(false),
        cv_out_pitch_8_connected(false),
        cv_out_mw_8_connected(false),
        cv_out_pressure_8_connected(false),
        cv_out_sustain_8_connected(false),
        // cv in values
        cv_in_gate_value(0.0),
        cv_in_note_value(0.0),
        cv_in_pitch_value(0.0),
        cv_in_mw_value(0.0),
        cv_in_pressure_value(0.0),
        cv_in_sustain_value(0.0),
        cv_in_voice_value(0.0),
        // processed values
        pitch_bend_with_cv(0.0),
        mod_wheel_with_cv(0.0),
        pressure_with_cv(0.0),
        sustain_with_cv(0.0)
    {}
    // copy
    void copy(data_t *newData) {
        master_tune = newData->master_tune;
        master_tune_value = newData->master_tune_value;
        system_sample_rate = newData->system_sample_rate;
        tempo = newData->tempo;
        pitch_bend = newData->pitch_bend;
        mod_wheel = newData->mod_wheel;
        pressure = newData->pressure;
        sustain = newData->sustain;
        hold = newData->hold;
        chord = newData->chord;
        freeze = newData->freeze;
        octave = newData->octave;
        auto_selection = newData->auto_selection;
        num_voices = newData->num_voices;
        combination = newData->combination;
        order_selection = newData->order_selection;
        start_position = newData->start_position;
        reassign = newData->reassign;
        reset = newData->reset;
        continuous = newData->continuous;
        voice_polarity = newData->voice_polarity;
        mode = newData->mode;
        cv_in_gate_connected = newData->cv_in_gate_connected;
        cv_in_note_connected = newData->cv_in_note_connected;
        cv_in_pitch_connected = newData->cv_in_pitch_connected;
        cv_in_mw_connected = newData->cv_in_mw_connected;
        cv_in_pressure_connected = newData->cv_in_pressure_connected;
        cv_in_sustain_connected = newData->cv_in_sustain_connected;
        cv_in_voice_connected = newData->cv_in_voice_connected;
        cv_out_gate_1_connected = newData->cv_out_gate_1_connected;
        cv_out_note_1_connected = newData->cv_out_note_1_connected;
        cv_out_pitch_1_connected = newData->cv_out_pitch_1_connected;
        cv_out_mw_1_connected = newData->cv_out_mw_1_connected;
        cv_out_pressure_1_connected = newData->cv_out_pressure_1_connected;
        cv_out_sustain_1_connected = newData->cv_out_sustain_1_connected;
        cv_out_gate_2_connected = newData->cv_out_gate_2_connected;
        cv_out_note_2_connected = newData->cv_out_note_2_connected;
        cv_out_pitch_2_connected = newData->cv_out_pitch_2_connected;
        cv_out_mw_2_connected = newData->cv_out_mw_2_connected;
        cv_out_pressure_2_connected = newData->cv_out_pressure_2_connected;
        cv_out_sustain_2_connected = newData->cv_out_sustain_2_connected;
        cv_out_gate_3_connected = newData->cv_out_gate_3_connected;
        cv_out_note_3_connected = newData->cv_out_note_3_connected;
        cv_out_pitch_3_connected = newData->cv_out_pitch_3_connected;
        cv_out_mw_3_connected = newData->cv_out_mw_3_connected;
        cv_out_pressure_3_connected = newData->cv_out_pressure_3_connected;
        cv_out_sustain_3_connected = newData->cv_out_sustain_3_connected;
        cv_out_gate_4_connected = newData->cv_out_gate_4_connected;
        cv_out_note_4_connected = newData->cv_out_note_4_connected;
        cv_out_pitch_4_connected = newData->cv_out_pitch_4_connected;
        cv_out_mw_4_connected = newData->cv_out_mw_4_connected;
        cv_out_pressure_4_connected = newData->cv_out_pressure_4_connected;
        cv_out_sustain_4_connected = newData->cv_out_sustain_4_connected;
        cv_out_gate_5_connected = newData->cv_out_gate_5_connected;
        cv_out_note_5_connected = newData->cv_out_note_5_connected;
        cv_out_pitch_5_connected = newData->cv_out_pitch_5_connected;
        cv_out_mw_5_connected = newData->cv_out_mw_5_connected;
        cv_out_pressure_5_connected = newData->cv_out_pressure_5_connected;
        cv_out_sustain_5_connected = newData->cv_out_sustain_5_connected;
        cv_out_gate_6_connected = newData->cv_out_gate_6_connected;
        cv_out_note_6_connected = newData->cv_out_note_6_connected;
        cv_out_pitch_6_connected = newData->cv_out_pitch_6_connected;
        cv_out_mw_6_connected = newData->cv_out_mw_6_connected;
        cv_out_pressure_6_connected = newData->cv_out_pressure_6_connected;
        cv_out_sustain_6_connected = newData->cv_out_sustain_6_connected;
        cv_out_gate_7_connected = newData->cv_out_gate_7_connected;
        cv_out_note_7_connected = newData->cv_out_note_7_connected;
        cv_out_pitch_7_connected = newData->cv_out_pitch_7_connected;
        cv_out_mw_7_connected = newData->cv_out_mw_7_connected;
        cv_out_pressure_7_connected = newData->cv_out_pressure_7_connected;
        cv_out_sustain_7_connected = newData->cv_out_sustain_7_connected;
        cv_out_gate_8_connected = newData->cv_out_gate_8_connected;
        cv_out_note_8_connected = newData->cv_out_note_8_connected;
        cv_out_pitch_8_connected = newData->cv_out_pitch_8_connected;
        cv_out_mw_8_connected = newData->cv_out_mw_8_connected;
        cv_out_pressure_8_connected = newData->cv_out_pressure_8_connected;
        cv_out_sustain_8_connected = newData->cv_out_sustain_8_connected;
        cv_in_gate_value = newData->cv_in_gate_value;
        cv_in_note_value = newData->cv_in_note_value;
        cv_in_pitch_value = newData->cv_in_pitch_value;
        cv_in_mw_value = newData->cv_in_mw_value;
        cv_in_pressure_value = newData->cv_in_pressure_value;
        cv_in_sustain_value = newData->cv_in_sustain_value;
        cv_in_voice_value = newData->cv_in_voice_value;
        pitch_bend_with_cv = newData->pitch_bend_with_cv;
        mod_wheel_with_cv = newData->mod_wheel_with_cv;
        pressure_with_cv = newData->pressure_with_cv;
        sustain_with_cv = newData->sustain_with_cv;
    }
    // tick
    void tick(int divider) {
        if (counter == 0) {
            counter = divider;
            counter--;
        }
        else {
            counter--;
            return;
        }
        // Calculate filtered properties and ranged values
    }
};


