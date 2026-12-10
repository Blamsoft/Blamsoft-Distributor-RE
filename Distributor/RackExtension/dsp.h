#define BATCH_SIZE 64
#define NOTE_LIST_SIZE 32
#define NUM_VOICES 8

typedef struct note {
	int startIndex;
	int midiNum;
	int velocity;
	bool isPressed;
	bool isOn;
	int tag;
	bool needsAssignment;
	struct note *next;
	struct note *prev;
} note_t;

typedef struct voice {
	struct note *note;
	bool assignable;
	int lastMidiNum;
	bool hold;
	bool sustain;
	bool steal;
} voice_t;

class pole_t {
private:
	double y_n_1;
public:
	pole_t(void) : y_n_1(0.0) {
	}
	pole_t(double y_n_1_init) : y_n_1(y_n_1_init) {
	}
	inline double tick(int system_sample_rate, double x_n, double p) {
		double b0 = (44100.0/system_sample_rate)*(1.0 - p);
		double a1 = b0 - 1.0;
		double y_n = b0*x_n - a1*y_n_1;
		y_n_1 = y_n;
		return y_n;
	}
};

class dsp_t {
private:
	int mode_prev;
	class PolyCV_sender_t *polycv_sender;
	class PolyCV_receiver_t *polycv_receiver;
	bool polygate_valid_prev;
	bool polynote_valid_prev;
	double cv_out_gate_prev[NUM_VOICES];
	double cv_out_note_prev[NUM_VOICES];
	note_t note_list[NOTE_LIST_SIZE];
	note_t *head;
	note_t *tail;
	pole_t *spinner_pole;
	int nextVoice;
	int lastVoice;
	bool increasing;
	voice_t voices[NUM_VOICES];
	double spinner;
	double gate_value_prev;
	bool hold_prev;
	bool chordMode;
	bool chord_prev;
	int chord[NUM_VOICES];
	int chordRoot;
	int cvMidiNum;
	// GUI Interface
	class data_t *const properties;
	class outputs_t *const outputs;
	// Functions
	bool use_note_buffer(void);
	void push_note_event(int channel, int note);
	void push_gate_event(int channel, int gate);
	void voiceAssign(note_t *note);
	void voiceUnassign(note_t *note, bool force);
	void processLamps(void);
	void processSpinner(void);
	void processInputs(void);
	void processData(void);
	void processAssignments(void);
	void processVoices(void);
	void processOutputs(void);
public:
	// Public Interface
	dsp_t(data_t *const properties_init, outputs_t *const outputs_init);
	void reset(void);
	void init(const dsp_t *const prev);
	void process(int batch_size);
	void note(int startIndex, int midiNum, int velocity);
	void transport(double play_position);
};

