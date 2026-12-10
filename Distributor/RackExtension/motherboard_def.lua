-- Distributor Properties Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "1.0"

custom_properties = jbox.property_set{
    document_owner = {
        properties = {
            pitch_bend = jbox.performance_pitchbend{
                property_tag = 200,
                ui_name = jbox.ui_text("Pitch Wheel"),
            },
            mod_wheel = jbox.performance_modwheel{
                property_tag = 201,
                ui_name = jbox.ui_text("Mod Wheel"),
            },
            pressure = jbox.performance_aftertouch{
                property_tag = 202,
            },
            sustain = jbox.performance_sustainpedal{
                property_tag = 203,
            },
            hold = jbox.boolean{
                property_tag = 204,
                default = false,
                ui_name = jbox.ui_text("Hold"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            chord = jbox.boolean{
                property_tag = 205,
                default = false,
                ui_name = jbox.ui_text("Chord"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            freeze = jbox.boolean{
                property_tag = 206,
                default = false,
                ui_name = jbox.ui_text("Freeze"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            octave = jbox.number{
                property_tag = 207,
                default = 3,
                steps = 8,
                ui_name = jbox.ui_text("Octave"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                    jbox.ui_text("3"),
                    jbox.ui_text("4"),
                    jbox.ui_text("5"),
                    jbox.ui_text("6"),
                    jbox.ui_text("7"),
                    jbox.ui_text("8"),
                },
            },
            auto_selection = jbox.number{
                property_tag = 208,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Voices Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Manual"),
                    jbox.ui_text("Auto"),
                },
            },
            num_voices = jbox.number{
                property_tag = 209,
                default = 7,
                steps = 8,
                ui_name = jbox.ui_text("Number of Voices"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                    jbox.ui_text("3"),
                    jbox.ui_text("4"),
                    jbox.ui_text("5"),
                    jbox.ui_text("6"),
                    jbox.ui_text("7"),
                    jbox.ui_text("8"),
                },
            },
            combination = jbox.number{
                property_tag = 210,
                default = 0,
                steps = 4,
                ui_name = jbox.ui_text("Combination"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Single"),
                    jbox.ui_text("Double"),
                    jbox.ui_text("Quad"),
                    jbox.ui_text("Unison"),
                },
            },
            order_selection = jbox.number{
                property_tag = 211,
                default = 0,
                steps = 4,
                ui_name = jbox.ui_text("Order Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Positive"),
                    jbox.ui_text("Negative"),
                    jbox.ui_text("Positive/Negative"),
                    jbox.ui_text("Random"),
                },
            },
            start_position = jbox.number{
                property_tag = 212,
                default = 0,
                steps = 8,
                ui_name = jbox.ui_text("Start Position"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                    jbox.ui_text("3"),
                    jbox.ui_text("4"),
                    jbox.ui_text("5"),
                    jbox.ui_text("6"),
                    jbox.ui_text("7"),
                    jbox.ui_text("8"),
                },
            },
            reassign = jbox.number{
                property_tag = 213,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Reassign"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            reset = jbox.number{
                property_tag = 214,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Reset"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            continuous = jbox.number{
                property_tag = 215,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Continuous"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            voice_polarity = jbox.number{
                property_tag = 216,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Voice Polarity"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Unipoloar"),
                    jbox.ui_text("Bipolar"),
                },
            },
            mode = jbox.number{
                property_tag = 217,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Monophonic"),
                    jbox.ui_text("Polyphonic"),
                },
            },
        },
    },
    rtc_owner = {
        properties = {
            instance = jbox.native_object{
                property_tag = 218,
                default = {"Instance", {}}
            },
        }
    },
    rt_owner = {
        properties = {
            spinner = jbox.number{
                property_tag = 219,
                default = 0,
                ui_name = jbox.ui_text("Spinner"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            voice_lamp_1 = jbox.number{
                property_tag = 220,
                default = 0,
                ui_name = jbox.ui_text("Voice 1 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            voice_lamp_2 = jbox.number{
                property_tag = 221,
                default = 0,
                ui_name = jbox.ui_text("Voice 2 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            voice_lamp_3 = jbox.number{
                property_tag = 222,
                default = 0,
                ui_name = jbox.ui_text("Voice 3 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            voice_lamp_4 = jbox.number{
                property_tag = 223,
                default = 0,
                ui_name = jbox.ui_text("Voice 4 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            voice_lamp_5 = jbox.number{
                property_tag = 224,
                default = 0,
                ui_name = jbox.ui_text("Voice 5 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            voice_lamp_6 = jbox.number{
                property_tag = 225,
                default = 0,
                ui_name = jbox.ui_text("Voice 6 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            voice_lamp_7 = jbox.number{
                property_tag = 226,
                default = 0,
                ui_name = jbox.ui_text("Voice 7 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            voice_lamp_8 = jbox.number{
                property_tag = 227,
                default = 0,
                ui_name = jbox.ui_text("Voice 8 Lamp"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
        }
    }
}

midi_implementation_chart = {
    midi_cc_chart = {
        [4]  = "/custom_properties/hold",
        [5]  = "/custom_properties/chord",
        [7]  = "/custom_properties/freeze",
        [8]  = "/custom_properties/octave",
        [10]  = "/custom_properties/auto_selection",
        [12]  = "/custom_properties/num_voices",
        [13]  = "/custom_properties/combination",
        [14]  = "/custom_properties/order_selection",
        [15]  = "/custom_properties/start_position",
        [16]  = "/custom_properties/reassign",
        [17]  = "/custom_properties/reset",
        [18]  = "/custom_properties/continuous",
    }
}

remote_implementation_chart = {
    ["/custom_properties/hold"] = { internal_name = "Hold", short_ui_name = jbox.ui_text("Hold"), shortest_ui_name = jbox.ui_text("Hold")},
    ["/custom_properties/chord"] = { internal_name = "Chord", short_ui_name = jbox.ui_text("Chord"), shortest_ui_name = jbox.ui_text("Chrd")},
    ["/custom_properties/freeze"] = { internal_name = "Freeze", short_ui_name = jbox.ui_text("Freeze"), shortest_ui_name = jbox.ui_text("Frz")},
    ["/custom_properties/octave"] = { internal_name = "Octave", short_ui_name = jbox.ui_text("Octave"), shortest_ui_name = jbox.ui_text("Oct")},
    ["/custom_properties/auto_selection"] = { internal_name = "Voices Mode", short_ui_name = jbox.ui_text("Man/Auto"), shortest_ui_name = jbox.ui_text("VSel")},
    ["/custom_properties/num_voices"] = { internal_name = "Number of Voices", short_ui_name = jbox.ui_text("Num Vox"), shortest_ui_name = jbox.ui_text("VNum")},
    ["/custom_properties/combination"] = { internal_name = "Combination", short_ui_name = jbox.ui_text("Combine"), shortest_ui_name = jbox.ui_text("Cmb")},
    ["/custom_properties/order_selection"] = { internal_name = "Order Mode", short_ui_name = jbox.ui_text("Order"), shortest_ui_name = jbox.ui_text("Ord")},
    ["/custom_properties/start_position"] = { internal_name = "Start Position", short_ui_name = jbox.ui_text("Strt Pos"), shortest_ui_name = jbox.ui_text("SPos")},
    ["/custom_properties/reassign"] = { internal_name = "Reassign", short_ui_name = jbox.ui_text("Reassign"), shortest_ui_name = jbox.ui_text("Rsgn")},
    ["/custom_properties/reset"] = { internal_name = "Reset", short_ui_name = jbox.ui_text("Reset"), shortest_ui_name = jbox.ui_text("Rset")},
    ["/custom_properties/continuous"] = { internal_name = "Continuous", short_ui_name = jbox.ui_text("Continue"), shortest_ui_name = jbox.ui_text("Cnt")},
}

ui_groups = {
    {
        ui_name = jbox.ui_text("Performance"),
        properties = {
            "/custom_properties/hold",
            "/custom_properties/chord",
            "/custom_properties/freeze",
        }
    },
    {
        ui_name = jbox.ui_text("Voices"),
        properties = {
            "/custom_properties/auto_selection",
            "/custom_properties/num_voices",
            "/custom_properties/combination",
        }
    },
    {
        ui_name = jbox.ui_text("Pattern"),
        properties = {
            "/custom_properties/reassign",
            "/custom_properties/reset",
            "/custom_properties/continuous",
        }
    },
}

audio_inputs = {
}

audio_outputs = {
}

cv_inputs = {
    cv_in_gate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate")
    },
    cv_in_note = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note")
    },
    cv_in_pitch = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pitch")
    },
    cv_in_mw = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input MW")
    },
    cv_in_pressure = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pressure")
    },
    cv_in_sustain = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Sustain")
    },
    cv_in_voice = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Voice")
    },
}

cv_outputs = {
    cv_out_gate_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 1 Gate")
    },
    cv_out_note_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 1 Note")
    },
    cv_out_pitch_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 1 Pitch")
    },
    cv_out_mw_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 1 MW")
    },
    cv_out_pressure_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 1 Pressure")
    },
    cv_out_sustain_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 1 Sustain")
    },
    cv_out_gate_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 2 Gate")
    },
    cv_out_note_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 2 Note")
    },
    cv_out_pitch_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 2 Pitch")
    },
    cv_out_mw_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 2 MW")
    },
    cv_out_pressure_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 2 Pressure")
    },
    cv_out_sustain_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 2 Sustain")
    },
    cv_out_gate_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 3 Gate")
    },
    cv_out_note_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 3 Note")
    },
    cv_out_pitch_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 3 Pitch")
    },
    cv_out_mw_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 3 MW")
    },
    cv_out_pressure_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 3 Pressure")
    },
    cv_out_sustain_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 3 Sustain")
    },
    cv_out_gate_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 4 Gate")
    },
    cv_out_note_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 4 Note")
    },
    cv_out_pitch_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 4 Pitch")
    },
    cv_out_mw_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 4 MW")
    },
    cv_out_pressure_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 4 Pressure")
    },
    cv_out_sustain_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 4 Sustain")
    },
    cv_out_gate_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 5 Gate")
    },
    cv_out_note_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 5 Note")
    },
    cv_out_pitch_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 5 Pitch")
    },
    cv_out_mw_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 5 MW")
    },
    cv_out_pressure_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 5 Pressure")
    },
    cv_out_sustain_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 5 Sustain")
    },
    cv_out_gate_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 6 Gate")
    },
    cv_out_note_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 6 Note")
    },
    cv_out_pitch_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 6 Pitch")
    },
    cv_out_mw_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 6 MW")
    },
    cv_out_pressure_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 6 Pressure")
    },
    cv_out_sustain_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 6 Sustain")
    },
    cv_out_gate_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 7 Gate")
    },
    cv_out_note_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 7 Note")
    },
    cv_out_pitch_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 7 Pitch")
    },
    cv_out_mw_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 7 MW")
    },
    cv_out_pressure_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 7 Pressure")
    },
    cv_out_sustain_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 7 Sustain")
    },
    cv_out_gate_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 8 Gate")
    },
    cv_out_note_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 8 Note")
    },
    cv_out_pitch_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 8 Pitch")
    },
    cv_out_mw_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 8 MW")
    },
    cv_out_pressure_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 8 Pressure")
    },
    cv_out_sustain_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Voice 8 Sustain")
    },
}

jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_inputs/cv_in_gate",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_inputs/cv_in_note",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_inputs/cv_in_pitch",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_inputs/cv_in_mw",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_1",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_1",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_1",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_1",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_2",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_2",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_2",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_2",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_3",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_3",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_3",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_3",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_4",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_4",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_4",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_4",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_5",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_5",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_5",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_5",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_6",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_6",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_6",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_6",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_7",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_7",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_7",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_7",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_8",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_8",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_outputs/cv_out_pitch_8",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_outputs/cv_out_mw_8",
    auto_route_enable = true
}

