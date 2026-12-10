cmake_minimum_required(VERSION 3.16)
project(DroidStar VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

if(IOS)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Multimedia Network Quick QuickControls2)
else()
    find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Multimedia Network Quick QuickControls2 SerialPort CorePrivate)
endif()

qt_standard_project_setup(REQUIRES 6.5)

set(app_icon_resource_windows "${CMAKE_CURRENT_SOURCE_DIR}/droidstar.rc")

qt_add_executable(DroidStar WIN32 MACOSX_BUNDLE
    CRCenc.cpp CRCenc.h
    DMRDefines.h
    Golay24128.cpp Golay24128.h
    M17Convolution.cpp M17Convolution.h
    M17Defines.h
    MMDVMDefines.h
    SHA256.cpp SHA256.h
    YSFConvolution.cpp YSFConvolution.h
    YSFFICH.cpp YSFFICH.h
    audioengine.cpp audioengine.h
    cbptc19696.cpp cbptc19696.h
    cgolay2087.cpp cgolay2087.h
    codec2/codebooks.cpp
    codec2/codec2.cpp
    codec2/codec2_api.h
    codec2/codec2_internal.h
    codec2/defines.h
    codec2/kiss_fft.cpp codec2/kiss_fft.h
    codec2/lpc.cpp codec2/lpc.h
    codec2/nlp.cpp codec2/nlp.h
    codec2/pack.cpp
    codec2/qbase.cpp codec2/qbase.h
    codec2/quantise.cpp codec2/quantise.h
    chamming.cpp chamming.h
    crs129.cpp crs129.h
    dcs.cpp dcs.h
    dmr.cpp dmr.h
    droidstar.cpp droidstar.h
    httpmanager.cpp httpmanager.h
    iax.cpp iax.h
    iaxdefines.h
    m17.cpp m17.h
    main.cpp
    mbe/ambe/ambe.h mbe/ambe/bits_deinterleave_scatter.h mbe/ambe/bits_interleave_gather.h mbe/ambe/bits_pack_msb.h mbe/ambe/bits_popcount_parity.h mbe/ambe/bits_read_field.h mbe/ambe/bits_unpack_msb.h mbe/ambe/bits_unpack_msb32.h mbe/ambe/bits_write_field.h mbe/ambe/clean.h mbe/ambe/dct_cfft_bfp.h mbe/ambe/dct_fft_bitrev.h mbe/ambe/dct_fft_stage1_butterfly.h mbe/ambe/dct_fft_stage2_butterfly.h mbe/ambe/dct_forward.h mbe/ambe/dct_inverse.h mbe/ambe/dct_rfft_forward.h mbe/ambe/dct_rfft_inverse.h mbe/ambe/dct_rfft_split.h mbe/ambe/dct_rfft_split_butterfly_a.h mbe/ambe/dct_rfft_split_butterfly_b.h mbe/ambe/dec_amp_envelope_table.h mbe/ambe/dec_double_state.h mbe/ambe/dec_float_smooth.h mbe/ambe/dec_frame.h mbe/ambe/dec_frame_params.h mbe/ambe/dec_frame_unpack.h mbe/ambe/dec_gain_decode.h mbe/ambe/dec_halve_state.h mbe/ambe/dec_harmonic_ifft.h mbe/ambe/dec_harmonic_osc_add.h mbe/ambe/dec_init_entry.h mbe/ambe/dec_osc_phase_step.h mbe/ambe/dec_pairmask_select.h mbe/ambe/dec_params_commit.h mbe/ambe/dec_params_copy.h mbe/ambe/dec_params_copy_core.h mbe/ambe/dec_params_init.h mbe/ambe/dec_phase_advance.h mbe/ambe/dec_phase_logamp_pad.h mbe/ambe/dec_phase_regen.h mbe/ambe/dec_phase_regen_hilbert.h mbe/ambe/dec_pitch_frame_type.h mbe/ambe/dec_ramp_mac32.h mbe/ambe/dec_ramp_mac_hi.h mbe/ambe/dec_repeat_count_inc.h mbe/ambe/dec_spec_avg_resampled.h mbe/ambe/dec_spec_hf_scale.h mbe/ambe/dec_spectral_enhance.h mbe/ambe/dec_state_init.h mbe/ambe/dec_synthesize_frame.h mbe/ambe/dec_tone_frame_unpack.h mbe/ambe/dec_tone_params_init.h mbe/ambe/dec_tone_params_setup.h mbe/ambe/dec_unvoiced_synth.h mbe/ambe/dec_uv_band_inv_rms.h mbe/ambe/dec_uv_noise_window.h mbe/ambe/dec_uv_overlap_add.h mbe/ambe/dec_uv_spectrum_shape.h mbe/ambe/dec_voiced_harmonic_synth.h mbe/ambe/dec_voiced_level_smooth.h mbe/ambe/dec_voiced_osc_bank.h mbe/ambe/dec_voiced_synth.h mbe/ambe/dec_vuv_by_frame_type.h mbe/ambe/dec_vuv_carry_amp_limit.h mbe/ambe/dec_vuv_to_harmonics.h mbe/ambe/dstar_golay_dec.h mbe/ambe/enc_abs_sum_decim8.h mbe/ambe/enc_analysis_half.h mbe/ambe/enc_analyze_half.h mbe/ambe/enc_centroid7_q8.h mbe/ambe/enc_dtx_level_change.h mbe/ambe/enc_dtx_state_reset.h mbe/ambe/enc_energy_ratio128.h mbe/ambe/enc_fir7_sym_stride16.h mbe/ambe/enc_frame.h mbe/ambe/enc_frame_quantize.h mbe/ambe/enc_gain_adjust3.h mbe/ambe/enc_init_entry.h mbe/ambe/enc_input_hpf_gain.h mbe/ambe/enc_level_atten_gain.h mbe/ambe/enc_level_gate.h mbe/ambe/enc_level_tracker.h mbe/ambe/enc_log_gain_adjust.h mbe/ambe/enc_logspec_floor.h mbe/ambe/enc_noise_suppress.h mbe/ambe/enc_ns_gain_floor_blend.h mbe/ambe/enc_ns_log_gain.h mbe/ambe/enc_ns_smooth_gain_3x3.h mbe/ambe/enc_ns_spec_mix.h mbe/ambe/enc_ns_spec_sub_gain.h mbe/ambe/enc_peak_hold_diff.h mbe/ambe/enc_quant_gain_spectrum.h mbe/ambe/enc_spec_amps_stage.h mbe/ambe/enc_state_init.h mbe/ambe/enc_subband_analysis.h mbe/ambe/enc_subband_mag_frame.h mbe/ambe/enc_tf_peak_track.h mbe/ambe/enc_tone_detect.h mbe/ambe/enc_tone_detect_dtmf.h mbe/ambe/enc_tone_detect_pair_table.h mbe/ambe/enc_tone_detect_single.h mbe/ambe/enc_tone_detect_update.h mbe/ambe/enc_tone_dual_check.h mbe/ambe/enc_tone_frame.h mbe/ambe/enc_tone_frame_pack.h mbe/ambe/enc_tone_level_log2.h mbe/ambe/enc_tone_pair_power.h mbe/ambe/enc_tone_pair_select.h mbe/ambe/enc_tone_params_init.h mbe/ambe/enc_tone_peak_narrow_test.h mbe/ambe/enc_tone_pick_detected.h mbe/ambe/enc_tone_pick_max4.h mbe/ambe/enc_tone_shape_check.h mbe/ambe/enc_tone_spec_skirt.h mbe/ambe/enc_vad_band_diff_update.h mbe/ambe/enc_vad_band_reset.h mbe/ambe/enc_vad_band_track.h mbe/ambe/enc_vad_band_update.h mbe/ambe/enc_vad_band_weights.h mbe/ambe/enc_vad_decide.h mbe/ambe/enc_vad_energy_db.h mbe/ambe/enc_vad_frame.h mbe/ambe/enc_vad_gain_accum.h mbe/ambe/enc_vad_noise_level_update.h mbe/ambe/enc_voice_frame_quantize.h mbe/ambe/enc_vuv_pitch_final.h mbe/ambe/fec_chase_least_reliable.h mbe/ambe/fec_chase_test_patterns.h mbe/ambe/fec_dstar_frame_decode.h mbe/ambe/fec_dstar_frame_encode.h mbe/ambe/fec_encode_frame.h mbe/ambe/fec_frame_decode.h mbe/ambe/fec_frame_encode_entry.h mbe/ambe/fec_frame_quality_update.h mbe/ambe/fec_golay23_decode.h mbe/ambe/fec_golay23_error_trap.h mbe/ambe/fec_golay_c0_c1_decode.h mbe/ambe/fec_golay_encode.h mbe/ambe/fec_golay_soft_decode.h mbe/ambe/fec_golay_soft_metric.h mbe/ambe/fec_init.h mbe/ambe/fec_pn_descramble.h mbe/ambe/fec_soft_pack.h mbe/ambe/fec_state_init.h mbe/ambe/fix_add_float.h mbe/ambe/fix_align_exp16.h mbe/ambe/fix_align_exp32.h mbe/ambe/fix_band_max_norm.h mbe/ambe/fix_bfp_32to16.h mbe/ambe/fix_block_exp16.h mbe/ambe/fix_block_norm32.h mbe/ambe/fix_block_normalize16.h mbe/ambe/fix_ceil_hi.h mbe/ambe/fix_copy_shl16.h mbe/ambe/fix_cos_interp_mul.h mbe/ambe/fix_div_norm.h mbe/ambe/fix_div_s_l.h mbe/ambe/fix_div_s_sat.h mbe/ambe/fix_div_s_signed.h mbe/ambe/fix_div_subc.h mbe/ambe/fix_dot_norm.h mbe/ambe/fix_float_gt.h mbe/ambe/fix_float_lt.h mbe/ambe/fix_float_sub.h mbe/ambe/fix_float_vec_add32.h mbe/ambe/fix_floor_hi.h mbe/ambe/fix_index_weighted_sum.h mbe/ambe/fix_log2.h mbe/ambe/fix_log2_q.h mbe/ambe/fix_masked_max_norm.h mbe/ambe/fix_mpy_32_16_array.h mbe/ambe/fix_mult_array.h mbe/ambe/fix_one_minus_div.h mbe/ambe/fix_pow2.h mbe/ambe/fix_pow2_q.h mbe/ambe/fix_round_shl_array.h mbe/ambe/fix_shl_array.h mbe/ambe/fix_shl_array_sat.h mbe/ambe/fix_sqrt_norm.h mbe/ambe/fix_sqrt_vec15.h mbe/ambe/fix_sub_mean_scale.h mbe/ambe/fix_sum32_norm.h mbe/ambe/fix_sum32_norm_log2n.h mbe/ambe/fix_vec_max_idx16.h mbe/ambe/fix_vec_max_idx32.h mbe/ambe/fix_vec_mult_shift.h mbe/ambe/fix_vec_sum32_scaled.h mbe/ambe/offset_clamp.h mbe/ambe/pitch_analysis.h mbe/ambe/pitch_candidate_check.h mbe/ambe/pitch_comb_window_energy.h mbe/ambe/pitch_f0_lsq_update.h mbe/ambe/pitch_harmonic_band_sum.h mbe/ambe/pitch_index_to_f0_l.h mbe/ambe/pitch_log2_to_f0_l.h mbe/ambe/pitch_log_avg_to_f0_l.h mbe/ambe/pitch_lookahead_select.h mbe/ambe/pitch_parabolic_peak.h mbe/ambe/pitch_peak_search_iter.h mbe/ambe/pitch_peak_to_rest_ratio.h mbe/ambe/pitch_refine_step.h mbe/ambe/pitch_segment_periodicity.h mbe/ambe/pitch_select_final.h mbe/ambe/pitch_spectral_check.h mbe/ambe/pitch_track.h mbe/ambe/pitch_window_residual_ratio.h mbe/ambe/quant_gain_encode.h mbe/ambe/quant_gain_mean_encode.h mbe/ambe/quant_hoc_encode.h mbe/ambe/quant_params_init.h mbe/ambe/quant_pitch_encode.h mbe/ambe/quant_pitch_log.h mbe/ambe/quant_scalar_dec_block.h mbe/ambe/quant_scalar_enc_block.h mbe/ambe/quant_scalar_refine_dec.h mbe/ambe/quant_scalar_refine_enc.h mbe/ambe/quant_spec_gain_closed_loop.h mbe/ambe/quant_spectrum_encode.h mbe/ambe/quant_uniform_recon.h mbe/ambe/quant_vq_embedded_dec.h mbe/ambe/quant_vq_embedded_enc.h mbe/ambe/quant_vq_nearest.h mbe/ambe/quant_vuv_encode.h mbe/ambe/quant_vuv_index_to_mask.h mbe/ambe/quant_vuv_search.h mbe/ambe/spec_add_residual_fill56.h mbe/ambe/spec_band_energies_fixed.h mbe/ambe/spec_block_lengths.h mbe/ambe/spec_cplx_power.h mbe/ambe/spec_decode_log_amps.h mbe/ambe/spec_decode_prba_hoc.h mbe/ambe/spec_enh_apply_weights.h mbe/ambe/spec_enh_energy_renorm.h mbe/ambe/spec_enh_rm0_rm1.h mbe/ambe/spec_enh_weight_terms.h mbe/ambe/spec_frame_log_amps.h mbe/ambe/spec_frame_power_spectrum.h mbe/ambe/spec_harmonic_band_energies.h mbe/ambe/spec_harmonic_log_amps.h mbe/ambe/spec_lf_rolloff_quadratic.h mbe/ambe/spec_log2_to_linear.h mbe/ambe/spec_prba_dct_encode.h mbe/ambe/spec_prba_hoc_to_log_amps.h mbe/ambe/spec_pred_resample.h mbe/ambe/spec_predict_prev.h mbe/ambe/spec_rdft32.h mbe/ambe/spec_subband_fft_power.h mbe/ambe/spec_subband_mags.h mbe/ambe/spec_subband_power_bank.h mbe/ambe/spec_window_rfft_power.h mbe/ambe/tab_cos_q15.h mbe/ambe/tab_gain_steps.h mbe/ambe/tab_gain_vq.h mbe/ambe/tab_half_window_q15.h mbe/ambe/tab_hoc_steps.h mbe/ambe/tab_hoc_vq.h mbe/ambe/tab_ns_gain.h mbe/ambe/tab_prba_vq1.h mbe/ambe/tab_prba_vq2.h mbe/ambe/tab_recip_q15.h mbe/ambe/tab_refine_steps.h mbe/ambe/tab_tone_f0.h mbe/ambe/tab_tone_harmonics.h mbe/ambe/tab_tone_pair_ranges.h mbe/ambe/tab_vq_bits.h mbe/ambe/tab_vuv_mask4.h mbe/ambe/tab_vuv_mask5.h mbe/ambe/tab_vuv_mask6.h mbe/ambe/tab_vuv_mask8.h mbe/ambe/tab_vuv_patterns.h mbe/ambe/tab_vuv_sizes.h mbe/ambe/util_bfp_align_tables.h mbe/ambe/util_copy_dir.h mbe/ambe/util_fft_radix2_stage.h mbe/ambe/util_fill16.h mbe/ambe/util_gate_params_copy.h mbe/ambe/util_hpf_iir32.h mbe/ambe/util_lcg_rand.h mbe/ambe/util_lin_interp_resample.h mbe/ambe/util_mean16.h mbe/ambe/util_param_fields_xfer.h mbe/ambe/util_store_ptr.h mbe/ambe/util_sum16.h mbe/ambe/util_tone_amp_log2.h mbe/ambe/util_tone_id_class.h mbe/ambe/util_tone_level_to_log2.h mbe/ambe/util_window_sym.h mbe/ambe/vuv_analysis.h mbe/ambe/vuv_band_harmonic_energy.h mbe/ambe/vuv_band_measure_combine.h mbe/ambe/vuv_band_measure_frame.h mbe/ambe/vuv_band_measures.h mbe/ambe/vuv_band_soft_value.h mbe/ambe/vuv_band_weight.h mbe/ambe/vuv_band_weights.h mbe/ambe/vuv_decide_mask.h mbe/ambe/vuv_median3_smooth.h mbe/ambe2/ambe2.cpp mbe/ambe2/ambe2.h mbe/ambe2/analysis.cpp mbe/ambe2/analysis.h mbe/ambe2/api.cpp mbe/ambe2/codebook.cpp mbe/ambe2/codebook.h mbe/ambe2/codebook_set.cpp mbe/ambe2/constants.h mbe/ambe2/cosine.cpp mbe/ambe2/decoder.cpp mbe/ambe2/decoder.h mbe/ambe2/decoder_api.cpp mbe/ambe2/decoder_options.cpp mbe/ambe2/decoder_options.h mbe/ambe2/decoder_synth.cpp mbe/ambe2/decoder_synth.h mbe/ambe2/decoder_tables.cpp mbe/ambe2/decoder_tables.h mbe/ambe2/dequant.cpp mbe/ambe2/dequant.h mbe/ambe2/enc_analysis.cpp mbe/ambe2/enc_pitch_net.cpp mbe/ambe2/enc_tables.h mbe/ambe2/encoder.cpp mbe/ambe2/encoder.h mbe/ambe2/encoder_api.cpp mbe/ambe2/enhance.cpp mbe/ambe2/enhance.h mbe/ambe2/fastmath.cpp mbe/ambe2/fastmath.h mbe/ambe2/fec.cpp mbe/ambe2/fec.h mbe/ambe2/fft.cpp mbe/ambe2/fft.h mbe/ambe2/frame.cpp mbe/ambe2/frame.h mbe/ambe2/frame_layout.cpp mbe/ambe2/golay.cpp mbe/ambe2/halfrate.h mbe/ambe2/history.h mbe/ambe2/numeric.h mbe/ambe2/options.cpp mbe/ambe2/options.h mbe/ambe2/pitch.cpp mbe/ambe2/pitch.h mbe/ambe2/shape_quantizer.cpp mbe/ambe2/shape_quantizer.h mbe/ambe2/tables.h mbe/imbe/analysis.cpp mbe/imbe/analysis_state.h mbe/imbe/constants.h mbe/imbe/core.h mbe/imbe/decoder.cpp mbe/imbe/decoder_state.h mbe/imbe/encoder.cpp mbe/imbe/encoder_state.h mbe/imbe/imbe.cpp mbe/imbe/imbe.h mbe/imbe/native_tables.cpp mbe/imbe/native_tables.h mbe/imbe/numeric.cpp mbe/imbe/parameters.h mbe/imbe/predictor_state.h mbe/imbe/spectrum.cpp mbe/imbe/spectrum_tables.h mbe/imbe/synthesis.cpp mbe/imbe/synthesis_state.h mbe/imbe/tables.cpp mbe/mbevocoder.cpp mbe/mbevocoder.h mbe/vocoder_tables.h
    mbe/ambe/ambe.c mbe/ambe/bits_deinterleave_scatter.c mbe/ambe/bits_interleave_gather.c mbe/ambe/bits_pack_msb.c mbe/ambe/bits_popcount_parity.c mbe/ambe/bits_read_field.c mbe/ambe/bits_unpack_msb.c mbe/ambe/bits_unpack_msb32.c mbe/ambe/bits_write_field.c mbe/ambe/dct_cfft_bfp.c mbe/ambe/dct_fft_bitrev.c mbe/ambe/dct_fft_stage1_butterfly.c mbe/ambe/dct_fft_stage2_butterfly.c mbe/ambe/dct_forward.c mbe/ambe/dct_inverse.c mbe/ambe/dct_rfft_forward.c mbe/ambe/dct_rfft_inverse.c mbe/ambe/dct_rfft_split.c mbe/ambe/dct_rfft_split_butterfly_a.c mbe/ambe/dct_rfft_split_butterfly_b.c mbe/ambe/dec_amp_envelope_table.c mbe/ambe/dec_double_state.c mbe/ambe/dec_float_smooth.c mbe/ambe/dec_frame.c mbe/ambe/dec_frame_params.c mbe/ambe/dec_frame_unpack.c mbe/ambe/dec_gain_decode.c mbe/ambe/dec_halve_state.c mbe/ambe/dec_harmonic_ifft.c mbe/ambe/dec_harmonic_osc_add.c mbe/ambe/dec_init_entry.c mbe/ambe/dec_osc_phase_step.c mbe/ambe/dec_pairmask_select.c mbe/ambe/dec_params_commit.c mbe/ambe/dec_params_copy.c mbe/ambe/dec_params_copy_core.c mbe/ambe/dec_params_init.c mbe/ambe/dec_phase_advance.c mbe/ambe/dec_phase_logamp_pad.c mbe/ambe/dec_phase_regen.c mbe/ambe/dec_phase_regen_hilbert.c mbe/ambe/dec_pitch_frame_type.c mbe/ambe/dec_ramp_mac32.c mbe/ambe/dec_ramp_mac_hi.c mbe/ambe/dec_repeat_count_inc.c mbe/ambe/dec_spec_avg_resampled.c mbe/ambe/dec_spec_hf_scale.c mbe/ambe/dec_spectral_enhance.c mbe/ambe/dec_state_init.c mbe/ambe/dec_synthesize_frame.c mbe/ambe/dec_tone_frame_unpack.c mbe/ambe/dec_tone_params_init.c mbe/ambe/dec_tone_params_setup.c mbe/ambe/dec_unvoiced_synth.c mbe/ambe/dec_uv_band_inv_rms.c mbe/ambe/dec_uv_noise_window.c mbe/ambe/dec_uv_overlap_add.c mbe/ambe/dec_uv_spectrum_shape.c mbe/ambe/dec_voiced_harmonic_synth.c mbe/ambe/dec_voiced_level_smooth.c mbe/ambe/dec_voiced_osc_bank.c mbe/ambe/dec_voiced_synth.c mbe/ambe/dec_vuv_by_frame_type.c mbe/ambe/dec_vuv_carry_amp_limit.c mbe/ambe/dec_vuv_to_harmonics.c mbe/ambe/dstar_golay_dec.c mbe/ambe/enc_abs_sum_decim8.c mbe/ambe/enc_analysis_half.c mbe/ambe/enc_analyze_half.c mbe/ambe/enc_centroid7_q8.c mbe/ambe/enc_dtx_level_change.c mbe/ambe/enc_dtx_state_reset.c mbe/ambe/enc_energy_ratio128.c mbe/ambe/enc_fir7_sym_stride16.c mbe/ambe/enc_frame.c mbe/ambe/enc_frame_quantize.c mbe/ambe/enc_gain_adjust3.c mbe/ambe/enc_init_entry.c mbe/ambe/enc_input_hpf_gain.c mbe/ambe/enc_level_atten_gain.c mbe/ambe/enc_level_gate.c mbe/ambe/enc_level_tracker.c mbe/ambe/enc_log_gain_adjust.c mbe/ambe/enc_logspec_floor.c mbe/ambe/enc_noise_suppress.c mbe/ambe/enc_ns_gain_floor_blend.c mbe/ambe/enc_ns_log_gain.c mbe/ambe/enc_ns_smooth_gain_3x3.c mbe/ambe/enc_ns_spec_mix.c mbe/ambe/enc_ns_spec_sub_gain.c mbe/ambe/enc_peak_hold_diff.c mbe/ambe/enc_quant_gain_spectrum.c mbe/ambe/enc_spec_amps_stage.c mbe/ambe/enc_state_init.c mbe/ambe/enc_subband_analysis.c mbe/ambe/enc_subband_mag_frame.c mbe/ambe/enc_tf_peak_track.c mbe/ambe/enc_tone_detect.c mbe/ambe/enc_tone_detect_dtmf.c mbe/ambe/enc_tone_detect_pair_table.c mbe/ambe/enc_tone_detect_single.c mbe/ambe/enc_tone_detect_update.c mbe/ambe/enc_tone_dual_check.c mbe/ambe/enc_tone_frame.c mbe/ambe/enc_tone_frame_pack.c mbe/ambe/enc_tone_level_log2.c mbe/ambe/enc_tone_pair_power.c mbe/ambe/enc_tone_pair_select.c mbe/ambe/enc_tone_params_init.c mbe/ambe/enc_tone_peak_narrow_test.c mbe/ambe/enc_tone_pick_detected.c mbe/ambe/enc_tone_pick_max4.c mbe/ambe/enc_tone_shape_check.c mbe/ambe/enc_tone_spec_skirt.c mbe/ambe/enc_vad_band_diff_update.c mbe/ambe/enc_vad_band_reset.c mbe/ambe/enc_vad_band_track.c mbe/ambe/enc_vad_band_update.c mbe/ambe/enc_vad_band_weights.c mbe/ambe/enc_vad_decide.c mbe/ambe/enc_vad_energy_db.c mbe/ambe/enc_vad_frame.c mbe/ambe/enc_vad_gain_accum.c mbe/ambe/enc_vad_noise_level_update.c mbe/ambe/enc_voice_frame_quantize.c mbe/ambe/enc_vuv_pitch_final.c mbe/ambe/fec_chase_least_reliable.c mbe/ambe/fec_chase_test_patterns.c mbe/ambe/fec_dstar_frame_decode.c mbe/ambe/fec_dstar_frame_encode.c mbe/ambe/fec_encode_frame.c mbe/ambe/fec_frame_decode.c mbe/ambe/fec_frame_encode_entry.c mbe/ambe/fec_frame_quality_update.c mbe/ambe/fec_golay23_decode.c mbe/ambe/fec_golay23_error_trap.c mbe/ambe/fec_golay_c0_c1_decode.c mbe/ambe/fec_golay_encode.c mbe/ambe/fec_golay_soft_decode.c mbe/ambe/fec_golay_soft_metric.c mbe/ambe/fec_init.c mbe/ambe/fec_pn_descramble.c mbe/ambe/fec_soft_pack.c mbe/ambe/fec_state_init.c mbe/ambe/fix_add_float.c mbe/ambe/fix_align_exp16.c mbe/ambe/fix_align_exp32.c mbe/ambe/fix_band_max_norm.c mbe/ambe/fix_bfp_32to16.c mbe/ambe/fix_block_exp16.c mbe/ambe/fix_block_norm32.c mbe/ambe/fix_block_normalize16.c mbe/ambe/fix_ceil_hi.c mbe/ambe/fix_copy_shl16.c mbe/ambe/fix_cos_interp_mul.c mbe/ambe/fix_div_norm.c mbe/ambe/fix_div_s_l.c mbe/ambe/fix_div_s_sat.c mbe/ambe/fix_div_s_signed.c mbe/ambe/fix_div_subc.c mbe/ambe/fix_dot_norm.c mbe/ambe/fix_float_gt.c mbe/ambe/fix_float_lt.c mbe/ambe/fix_float_sub.c mbe/ambe/fix_float_vec_add32.c mbe/ambe/fix_floor_hi.c mbe/ambe/fix_index_weighted_sum.c mbe/ambe/fix_log2.c mbe/ambe/fix_log2_q.c mbe/ambe/fix_masked_max_norm.c mbe/ambe/fix_mpy_32_16.c mbe/ambe/fix_mpy_32_16_array.c mbe/ambe/fix_mult_array.c mbe/ambe/fix_one_minus_div.c mbe/ambe/fix_pow2.c mbe/ambe/fix_pow2_q.c mbe/ambe/fix_round_shl_array.c mbe/ambe/fix_shl_array.c mbe/ambe/fix_shl_array_sat.c mbe/ambe/fix_sqrt_norm.c mbe/ambe/fix_sqrt_vec15.c mbe/ambe/fix_sub_mean_scale.c mbe/ambe/fix_sum32_norm.c mbe/ambe/fix_sum32_norm_log2n.c mbe/ambe/fix_vec_max_idx16.c mbe/ambe/fix_vec_max_idx32.c mbe/ambe/fix_vec_mult_shift.c mbe/ambe/fix_vec_sum32_scaled.c mbe/ambe/offset_clamp.c mbe/ambe/pitch_analysis.c mbe/ambe/pitch_candidate_check.c mbe/ambe/pitch_comb_window_energy.c mbe/ambe/pitch_f0_lsq_update.c mbe/ambe/pitch_harmonic_band_sum.c mbe/ambe/pitch_index_to_f0_l.c mbe/ambe/pitch_log2_to_f0_l.c mbe/ambe/pitch_log_avg_to_f0_l.c mbe/ambe/pitch_lookahead_select.c mbe/ambe/pitch_parabolic_peak.c mbe/ambe/pitch_peak_search_iter.c mbe/ambe/pitch_peak_to_rest_ratio.c mbe/ambe/pitch_refine_step.c mbe/ambe/pitch_segment_periodicity.c mbe/ambe/pitch_select_final.c mbe/ambe/pitch_spectral_check.c mbe/ambe/pitch_track.c mbe/ambe/pitch_window_residual_ratio.c mbe/ambe/quant_gain_encode.c mbe/ambe/quant_gain_mean_encode.c mbe/ambe/quant_hoc_encode.c mbe/ambe/quant_params_init.c mbe/ambe/quant_pitch_encode.c mbe/ambe/quant_pitch_log.c mbe/ambe/quant_scalar_dec_block.c mbe/ambe/quant_scalar_enc_block.c mbe/ambe/quant_scalar_refine_dec.c mbe/ambe/quant_scalar_refine_enc.c mbe/ambe/quant_spec_gain_closed_loop.c mbe/ambe/quant_spectrum_encode.c mbe/ambe/quant_uniform_recon.c mbe/ambe/quant_vq_embedded_dec.c mbe/ambe/quant_vq_embedded_enc.c mbe/ambe/quant_vq_nearest.c mbe/ambe/quant_vuv_encode.c mbe/ambe/quant_vuv_index_to_mask.c mbe/ambe/quant_vuv_search.c mbe/ambe/spec_add_residual_fill56.c mbe/ambe/spec_band_energies_fixed.c mbe/ambe/spec_block_lengths.c mbe/ambe/spec_cplx_power.c mbe/ambe/spec_decode_log_amps.c mbe/ambe/spec_decode_prba_hoc.c mbe/ambe/spec_enh_apply_weights.c mbe/ambe/spec_enh_energy_renorm.c mbe/ambe/spec_enh_rm0_rm1.c mbe/ambe/spec_enh_weight_terms.c mbe/ambe/spec_frame_log_amps.c mbe/ambe/spec_frame_power_spectrum.c mbe/ambe/spec_harmonic_band_energies.c mbe/ambe/spec_harmonic_log_amps.c mbe/ambe/spec_lf_rolloff_quadratic.c mbe/ambe/spec_log2_to_linear.c mbe/ambe/spec_prba_dct_encode.c mbe/ambe/spec_prba_hoc_to_log_amps.c mbe/ambe/spec_pred_resample.c mbe/ambe/spec_predict_prev.c mbe/ambe/spec_rdft32.c mbe/ambe/spec_subband_fft_power.c mbe/ambe/spec_subband_mags.c mbe/ambe/spec_subband_power_bank.c mbe/ambe/spec_window_rfft_power.c mbe/ambe/tab_cos_q15.c mbe/ambe/tab_gain_steps.c mbe/ambe/tab_gain_vq.c mbe/ambe/tab_half_window_q15.c mbe/ambe/tab_hoc_steps.c mbe/ambe/tab_hoc_vq.c mbe/ambe/tab_ns_gain.c mbe/ambe/tab_prba_vq1.c mbe/ambe/tab_prba_vq2.c mbe/ambe/tab_recip_q15.c mbe/ambe/tab_refine_steps.c mbe/ambe/tab_tone_f0.c mbe/ambe/tab_tone_harmonics.c mbe/ambe/tab_tone_pair_ranges.c mbe/ambe/tab_vq_bits.c mbe/ambe/tab_vuv_mask4.c mbe/ambe/tab_vuv_mask5.c mbe/ambe/tab_vuv_mask6.c mbe/ambe/tab_vuv_mask8.c mbe/ambe/tab_vuv_patterns.c mbe/ambe/tab_vuv_sizes.c mbe/ambe/util_bfp_align_tables.c mbe/ambe/util_copy16.c mbe/ambe/util_copy_dir.c mbe/ambe/util_fft_radix2_stage.c mbe/ambe/util_fill16.c mbe/ambe/util_gate_params_copy.c mbe/ambe/util_hpf_iir32.c mbe/ambe/util_lcg_rand.c mbe/ambe/util_lin_interp_resample.c mbe/ambe/util_max16.c mbe/ambe/util_mean16.c mbe/ambe/util_param_fields_xfer.c mbe/ambe/util_store_ptr.c mbe/ambe/util_sum16.c mbe/ambe/util_tone_amp_log2.c mbe/ambe/util_tone_id_class.c mbe/ambe/util_tone_level_to_log2.c mbe/ambe/util_window_sym.c mbe/ambe/vuv_analysis.c mbe/ambe/vuv_band_harmonic_energy.c mbe/ambe/vuv_band_measure_combine.c mbe/ambe/vuv_band_measure_frame.c mbe/ambe/vuv_band_measures.c mbe/ambe/vuv_band_soft_value.c mbe/ambe/vuv_band_weight.c mbe/ambe/vuv_band_weights.c mbe/ambe/vuv_decide_mask.c mbe/ambe/vuv_median3_smooth.c
    mode.cpp mode.h
    nxdn.cpp nxdn.h
    p25.cpp p25.h
    ref.cpp ref.h
    xrf.cpp xrf.h
    ysf.cpp ysf.h
    ${app_icon_resource_windows}
)

qt_add_qml_module(DroidStar
    URI DroidStarApp
    VERSION 1.0
    QML_FILES Main.qml
    QML_FILES MainTab.qml
    QML_FILES SettingsTab.qml
    QML_FILES LogTab.qml
    QML_FILES HostsTab.qml
    QML_FILES AboutTab.qml
)

execute_process(
    COMMAND git rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
    OUTPUT_VARIABLE VERSION_NUMBER
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

target_compile_definitions(DroidStar PRIVATE
    QT_DEPRECATED_WARNINGS
    VERSION_NUMBER="${VERSION_NUMBER}"
)

target_link_libraries(DroidStar PRIVATE
    Qt::Core
    Qt::Gui
    Qt::Multimedia
    Qt::Network
    Qt::Quick
    Qt::QuickControls2
)

if(UNIX AND NOT IOS)
    target_link_libraries(DroidStar PRIVATE
        Qt::SerialPort
    )
endif()

if(WIN32)
    target_link_libraries(DroidStar PRIVATE
        Qt::SerialPort
        ws2_32
    )
    #add_compile_options(-static --enable-stdcall-fixup)
endif()

if(UNIX)
    target_link_libraries(DroidStar PRIVATE
        dl
    )
endif()

if(IOS)
   set(CMAKE_OSX_DEPLOYMENT_TARGET "18.0")
   target_sources(DroidStar PUBLIC
      iosaudiosession.mm
  )
endif()
if(APPLE)
    set(MY_BUNDLE_ID "com.dudetronics.90d5dd37.DroidStar")
	set(APP_VERSION_STRING "1.0.1")
	set(APP_ASSET_CATALOG "${CMAKE_CURRENT_SOURCE_DIR}/Images.xcassets")
	target_sources(DroidStar PUBLIC ${APP_ASSET_CATALOG})
	set_source_files_properties(${APP_ASSET_CATALOG} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(DroidStar PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER "${MY_BUNDLE_ID}"
        XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "${MY_BUNDLE_ID}"
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist
        XCODE_ATTRIBUTE_INFOLIST_FILE ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist
        XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon"
		MACOSX_BUNDLE_SHORT_VERSION_STRING "${APP_VERSION_STRING}"
		MACOSX_BUNDLE_BUNDLE_VERSION "${APP_VERSION_STRING}"
    )
    target_link_libraries(DroidStar PRIVATE
        "-framework AVFoundation"
    )
    qt_add_ios_ffmpeg_libraries(DroidStar)
endif()

if(ANDROID)
    target_link_libraries(DroidStar PRIVATE Qt6::CorePrivate)
    include(~/Android/Sdk/android_openssl/android_openssl.cmake)
    add_android_openssl_libraries(DroidStar)
    target_sources(DroidStar PUBLIC
        androidserialport.cpp androidserialport.h
    )

    set_target_properties(DroidStar PROPERTIES
       QT_ANDROID_PACKAGE_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/android
       QT_ANDROID_VERSION_CODE 102
       #QT_ANDROID_MIN_SDK_VERSION 31
    )
endif()

if(NOT IOS)
    target_sources(DroidStar PUBLIC
        serialambe.cpp serialambe.h
        serialmodem.cpp serialmodem.h
    )
endif()

if(FALSE) # set TRUE for flite
    target_compile_definitions(DroidStar PRIVATE
        USE_FLITE
    )
    target_link_libraries(DroidStar PRIVATE
        asound
        flite_cmu_us_awb
        flite_cmu_us_kal16
        flite_cmu_us_rms
        flite_cmu_us_slt
        flite_cmulex
        flite_usenglish
        flite
    )
endif()

install(TARGETS DroidStar
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_app_script(
    TARGET DroidStar
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
