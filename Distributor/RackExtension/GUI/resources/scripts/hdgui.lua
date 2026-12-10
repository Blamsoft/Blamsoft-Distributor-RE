-- Distributor GUI Script
-- Copyright 2012 Blamsoft, Inc.
format_version = "1.0"

front = jbox.panel{
	graphics= { main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/gui/Device_Name",
			},
		},
		jbox.pitch_wheel {
			graphics={
				main_node="/root/gui/Pitch_Wheel",
				boundaries={left=-6, right=6, bottom=-20, top=20}
			},
			value = "/custom_properties/pitch_bend",
			-- ui_name = "Pitch Wheel"
			-- performance = pitchbend
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Mod_Wheel",
				boundaries={left=-6, right=6, bottom=-20, top=20}
			},
			value="/custom_properties/mod_wheel",
			-- ui_name = "Mod Wheel"
			-- performance = modwheel
		},
		--jbox.number{
			-- value="/custom_properties/pressure",
			-- performance = aftertouch
		--},
		--jbox.number{
			-- value="/custom_properties/sustain",
			-- performance = sustainpedal
		--},
		-- ui_group = "Performance"
		-- Buttons
		jbox.momentary_button{
			graphics={
				main_node="/root/gui/Hold_Button",
				boundaries={left=-8, right=8, bottom=-8, top=8}
			},
			value = "/custom_properties/hold",
			-- ui_name = "Hold"
			-- short_ui_name = "Hold"
			-- shortest_ui_name = "Hold"
		},
		jbox.momentary_button{
			graphics={
				main_node="/root/gui/Chord_Button",
				boundaries={left=-8, right=8, bottom=-8, top=8}
			},
			value = "/custom_properties/chord",
			-- ui_name = "Chord"
			-- short_ui_name = "Chord"
			-- shortest_ui_name = "Chrd"
		},
		jbox.momentary_button{
			graphics={
				main_node="/root/gui/Freeze_Button",
				boundaries={left=-8, right=8, bottom=-8, top=8}
			},
			value = "/custom_properties/freeze",
			-- ui_name = "Freeze"
			-- short_ui_name = "Freeze"
			-- shortest_ui_name = "Frz"
		},
		-- ui_group = "none"
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Octave_Display",
			},
			value="/custom_properties/octave",
			-- ui_name = "Octave"
			-- short_ui_name = "Octave"
			-- shortest_ui_name = "Oct"
			-- ui_selector_text = "1"
			-- ui_selector_text = "2"
			-- ui_selector_text = "3"
			-- ui_selector_text = "4"
			-- ui_selector_text = "5"
			-- ui_selector_text = "6"
			-- ui_selector_text = "7"
			-- ui_selector_text = "8"
			-- default = 3
		},
		jbox.up_down_button{
			graphics={
				main_node="/root/gui/Octave_Up_Down_Button",
				boundaries={left=-4, right=4, bottom=-10, top=10}
			},
			value = "/custom_properties/octave",
		},
		-- ui_group = "Voices"
		-- Voices
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Auto_Selector",
				boundaries={left=-15, right=15, bottom=-20, top=15},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/auto_selection",
			-- ui_name = "Voices Mode"
			-- short_ui_name = "Man/Auto"
			-- shortest_ui_name = "VSel"
			-- ui_selector_text = "Manual"
			-- ui_selector_text = "Auto"
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Voices_Display",
			},
			value="/custom_properties/num_voices",
			-- ui_name = "Number of Voices"
			-- short_ui_name = "Num Vox"
			-- shortest_ui_name = "VNum"
			-- ui_selector_text = "1"
			-- ui_selector_text = "2"
			-- ui_selector_text = "3"
			-- ui_selector_text = "4"
			-- ui_selector_text = "5"
			-- ui_selector_text = "6"
			-- ui_selector_text = "7"
			-- ui_selector_text = "8"
			-- default = 7
		},
		jbox.up_down_button{
			graphics={
				main_node="/root/gui/Voices_Up_Down_Button",
				boundaries={left=-4, right=4, bottom=-10, top=10}
			},
			value = "/custom_properties/num_voices",
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Combination_Fader",
				boundaries={left=-35, right=35, bottom=-5, top=5},
				hit_boundaries={left=-35, right=35, bottom=-5, top=5},
			},
			value = "/custom_properties/combination",
			orientation = "horizontal"
			-- ui_name = "Combination"
			-- short_ui_name = "Combine"
			-- shortest_ui_name = "Cmb"
			-- ui_selector_text = "Single"
			-- ui_selector_text = "Double"
			-- ui_selector_text = "Quad"
			-- ui_selector_text = "Unison"
		},
		-- ui_group = "none"
		-- Order
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Order_Selector",
				boundaries={left=-15, right=15, bottom=-20, top=15},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/order_selection",
			-- ui_name = "Order Mode"
			-- short_ui_name = "Order"
			-- shortest_ui_name = "Ord"
			-- ui_selector_text = "Positive"
			-- ui_selector_text = "Negative"
			-- ui_selector_text = "Positive/Negative"
			-- ui_selector_text = "Random"
		},
		-- ui_group = "none"
		-- Start
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Start_Display",
			},
			value="/custom_properties/start_position",
			-- ui_name = "Start Position"
			-- short_ui_name = "Strt Pos"
			-- shortest_ui_name = "SPos"
			-- ui_selector_text = "1"
			-- ui_selector_text = "2"
			-- ui_selector_text = "3"
			-- ui_selector_text = "4"
			-- ui_selector_text = "5"
			-- ui_selector_text = "6"
			-- ui_selector_text = "7"
			-- ui_selector_text = "8"
		},
		jbox.up_down_button{
			graphics={
				main_node="/root/gui/Start_Up_Down_Button",
				boundaries={left=-4, right=4, bottom=-10, top=10}
			},
			value = "/custom_properties/start_position",
		},
		-- ui_group = "Pattern"
		-- Switches
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Reasign",
				boundaries={left=-5, right=5, bottom=-10, top=10}
			},
			value = "/custom_properties/reassign",
			-- ui_name = "Reassign"
			-- short_ui_name = "Reassign"
			-- shortest_ui_name = "Rsgn"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- default = 1
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Reset",
				boundaries={left=-5, right=5, bottom=-10, top=10}
			},
			value = "/custom_properties/reset",
			-- ui_name = "Reset"
			-- short_ui_name = "Reset"
			-- shortest_ui_name = "Rset"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Continuous",
				boundaries={left=-5, right=5, bottom=-10, top=10}
			},
			value = "/custom_properties/continuous",
			-- ui_name = "Continuous"
			-- short_ui_name = "Continue"
			-- shortest_ui_name = "Cnt"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- default = 1
		},
		-- ui_group = "none"
		-- Voice Spinner
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner",
				boundaries={left=-18.75, right=18.75, bottom=-18.75, top=18.75},
			},
			value="/custom_properties/spinner",
			-- ui_name = "Spinner"
			-- rt_owner = true
			-- min = 0
			-- max = 1
			-- decimals = 1
		},
		-- Voice Lamps
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_1/Voice_Lamp",
				boundaries={left=-4.0, right=4.0, bottom=-4.0, top=4.0},
			},
			value="/custom_properties/voice_lamp_1",
			-- ui_name = "Voice 1 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_2/Voice_Lamp",
				boundaries={left=-2.1, right=2.1, bottom=-2.1, top=2.1},
			},
			value="/custom_properties/voice_lamp_2",
			-- ui_name = "Voice 2 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_3/Voice_Lamp",
				boundaries={left=-4.0, right=4.0, bottom=-4.0, top=4.0},
			},
			value="/custom_properties/voice_lamp_3",
			-- ui_name = "Voice 3 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_4/Voice_Lamp",
				boundaries={left=-2.1, right=2.1, bottom=-2.1, top=2.1},
			},
			value="/custom_properties/voice_lamp_4",
			-- ui_name = "Voice 4 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_5/Voice_Lamp",
				boundaries={left=-4.0, right=4.0, bottom=-4.0, top=4.0},
			},
			value="/custom_properties/voice_lamp_5",
			-- ui_name = "Voice 5 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_6/Voice_Lamp",
				boundaries={left=-2.1, right=2.1, bottom=-2.1, top=2.1},
			},
			value="/custom_properties/voice_lamp_6",
			-- ui_name = "Voice 6 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_7/Voice_Lamp",
				boundaries={left=-4.0, right=4.0, bottom=-4.0, top=4.0},
			},
			value="/custom_properties/voice_lamp_7",
			-- ui_name = "Voice 7 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Spinner/Voice_8/Voice_Lamp",
				boundaries={left=-2.1, right=2.1, bottom=-2.1, top=2.1},
			},
			value="/custom_properties/voice_lamp_8",
			-- ui_name = "Voice 8 Lamp"
			-- min = 0
			-- max = 10
			-- decimals = 0
			-- rt_owner = true
			-- stepped = true
		},
	},
}

back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- CV Inputs
		-- Performance
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_Gate",
			},
			socket = "/cv_inputs/cv_in_gate",
			-- ui_name = "CV Input Gate"
			-- routing_target = gate
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_Note",
			},
			socket = "/cv_inputs/cv_in_note",
			-- ui_name = "CV Input Note"
			-- routing_target = pitch
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_Pitch",
			},
			socket = "/cv_inputs/cv_in_pitch",
			-- ui_name = "CV Input Pitch"
			-- value = "/custom_properties/pitch_bend"
			-- routing_target = pitch_wheel
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_MW",
			},
			socket = "/cv_inputs/cv_in_mw",
			-- ui_name = "CV Input MW"
			-- value = "/custom_properties/mod_wheel"
			-- routing_target = mod_wheel
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_Pressure",
			},
			socket = "/cv_inputs/cv_in_pressure",
			-- ui_name = "CV Input Pressure"
			-- value = "/custom_properties/pressure"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_Sustain",
			},
			socket = "/cv_inputs/cv_in_sustain",
			-- ui_name = "CV Input Sustain"
			-- value = "/custom_properties/sustain"
		},
		-- Voice
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_Voice",
			},
			socket = "/cv_inputs/cv_in_voice",
			-- ui_name = "CV Input Voice"
		},
		-- Voice Polarity Switch
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/CV_In_Sockets/CV_In_Voice_Switch",
				boundaries={left=-5, right=5, bottom=-10, top=10}
			},
			value = "/custom_properties/voice_polarity",
			-- ui_name = "Voice Polarity"
			-- ui_selector_text = "Unipoloar"
			-- ui_selector_text = "Bipolar"
			-- midi_cc = none
		},
		-- Mono/Poly Mode Switch
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/CV_In_Sockets/Mono_Poly_Switch",
				boundaries={left=-5, right=5, bottom=-10, top=10}
			},
			value = "/custom_properties/mode",
			-- ui_name = "Mode"
			-- ui_selector_text = "Monophonic"
			-- ui_selector_text = "Polyphonic"
			-- midi_cc = none
		},
		-- CV Outputs
		-- Group 1
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_1/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_1",
			-- ui_name = "CV Output Voice 1 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_1/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_1",
			-- ui_name = "CV Output Voice 1 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_1/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_1",
			-- ui_name = "CV Output Voice 1 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_1/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_1",
			-- ui_name = "CV Output Voice 1 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_1/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_1",
			-- ui_name = "CV Output Voice 1 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_1/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_1",
			-- ui_name = "CV Output Voice 1 Sustain"
		},
		-- Group 2
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_2/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_2",
			-- ui_name = "CV Output Voice 2 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_2/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_2",
			-- ui_name = "CV Output Voice 2 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_2/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_2",
			-- ui_name = "CV Output Voice 2 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_2/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_2",
			-- ui_name = "CV Output Voice 2 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_2/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_2",
			-- ui_name = "CV Output Voice 2 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_2/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_2",
			-- ui_name = "CV Output Voice 2 Sustain"
		},
		-- Group 3
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_3/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_3",
			-- ui_name = "CV Output Voice 3 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_3/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_3",
			-- ui_name = "CV Output Voice 3 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_3/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_3",
			-- ui_name = "CV Output Voice 3 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_3/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_3",
			-- ui_name = "CV Output Voice 3 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_3/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_3",
			-- ui_name = "CV Output Voice 3 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_3/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_3",
			-- ui_name = "CV Output Voice 3 Sustain"
		},
		-- Group 4
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_4/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_4",
			-- ui_name = "CV Output Voice 4 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_4/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_4",
			-- ui_name = "CV Output Voice 4 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_4/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_4",
			-- ui_name = "CV Output Voice 4 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_4/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_4",
			-- ui_name = "CV Output Voice 4 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_4/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_4",
			-- ui_name = "CV Output Voice 4 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_4/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_4",
			-- ui_name = "CV Output Voice 4 Sustain"
		},
		-- Group 5
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_5/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_5",
			-- ui_name = "CV Output Voice 5 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_5/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_5",
			-- ui_name = "CV Output Voice 5 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_5/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_5",
			-- ui_name = "CV Output Voice 5 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_5/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_5",
			-- ui_name = "CV Output Voice 5 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_5/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_5",
			-- ui_name = "CV Output Voice 5 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_5/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_5",
			-- ui_name = "CV Output Voice 5 Sustain"
		},
		-- Group 6
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_6/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_6",
			-- ui_name = "CV Output Voice 6 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_6/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_6",
			-- ui_name = "CV Output Voice 6 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_6/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_6",
			-- ui_name = "CV Output Voice 6 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_6/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_6",
			-- ui_name = "CV Output Voice 6 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_6/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_6",
			-- ui_name = "CV Output Voice 6 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_6/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_6",
			-- ui_name = "CV Output Voice 6 Sustain"
		},
		-- Group 7
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_7/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_7",
			-- ui_name = "CV Output Voice 7 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_7/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_7",
			-- ui_name = "CV Output Voice 7 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_7/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_7",
			-- ui_name = "CV Output Voice 7 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_7/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_7",
			-- ui_name = "CV Output Voice 7 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_7/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_7",
			-- ui_name = "CV Output Voice 7 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_7/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_7",
			-- ui_name = "CV Output Voice 7 Sustain"
		},
		-- Group 8
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_8/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_gate_8",
			-- ui_name = "CV Output Voice 8 Gate"
			-- routing_target = gate
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_8/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_note_8",
			-- ui_name = "CV Output Voice 8 Note"
			-- routing_target = pitch
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_8/CV_Out_Pitch",
			},
			socket = "/cv_outputs/cv_out_pitch_8",
			-- ui_name = "CV Output Voice 8 Pitch"
			-- routing_target = pitch_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_8/CV_Out_MW",
			},
			socket = "/cv_outputs/cv_out_mw_8",
			-- ui_name = "CV Output Voice 8 MW"
			-- routing_target = mod_wheel
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_8/CV_Out_Pressure",
			},
			socket = "/cv_outputs/cv_out_pressure_8",
			-- ui_name = "CV Output Voice 8 Pressure"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Out_Sockets_Group_8/CV_Out_Sustain",
			},
			socket = "/cv_outputs/cv_out_sustain_8",
			-- ui_name = "CV Output Voice 8 Sustain"
		},
		-- Placeholder
		jbox.placeholder{
			graphics={
				main_node="/root/gui/Placeholder",
			},
		},
	}
}

folded_front = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Voice Lamps
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_1/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_1",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_2/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_2",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_3/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_3",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_4/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_4",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_5/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_5",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_6/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_6",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_7/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_7",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/Lamps/Voice_8/Voice_Lamp",
			},
			value="/custom_properties/voice_lamp_8",
		},
	}
}

folded_back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	},
	cable_origin = { main_node="/root/Cable_Origin" }
}


































































