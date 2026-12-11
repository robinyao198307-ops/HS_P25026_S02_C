

        media_data_code_start = .;
#if AUDIO_CVP_TEXT_AT_RAM
	    *(.text._*)
		*(.data._*)
#endif
#if AUDIO_CVP_AEC_AT_RAM
        *(.jlsp_aec_code)
        *(.jlsp_aec_const)
#endif
#if AUDIO_CVP_NLP_AT_RAM
	    *(.nlp_code)
	    *(.nlp_const)
	    *(.qmf_code)
	    *(.qmf_const)
        *(.jlsp_nlp_code)
        *(.jlsp_nlp_const)
#endif
#if AUDIO_CVP_NS_AT_RAM
		*(.ns_code)
		*(.ns_const)
#endif
#if AUDIO_CVP_COMMON_AT_RAM
        *(.aec_mem)
	    *(.aec_mux)
		*(.aec_code)
		*(.aec_const)
		*(.res_code)
		*(.res_const)
        *(.bark_const)
		*(.fft_code)
		*(.fft_const)
	    *(.der_code)
	    *(.der_const)
#endif
#if AUDIO_CVP_DNS_AT_RAM
		. = ALIGN(4);
		*(.dns_common_data)
        *(.dns_param_data_single)
        *(.dns_param_data_dual)
		. = ALIGN(4);
#endif
#if AUDIO_CVP_AGC_AT_RAM
        *(.agc_code)
        *(.agc_const)
        *(.jlsp_agc_code)
        *(.jlsp_agc_const)
#endif
#if AUDIO_CVP_DMS_AT_RAM
        *(.dms_code)
        *(.dms_const)
        *(.jlsp_enc_code)
        *(.jlsp_enc_const)
        *(.jlsp_dms_hybrid_code)
        *(.jlsp_dms_hybrid_const)
	    *(.jlsp_dms_awn_code)
        *(.jlsp_dms_awn_const)
#endif
#if AUDIO_CVP_SMS_AT_RAM
        *(.sms_const)
        *(.sms_code)
#endif
#if AUDIO_CVP_PREP_AT_RAM
        *(.jlsp_prep_code)
        *(.jlsp_prep_const)
#endif
#if AUDIO_CVP_WN_AT_RAM
        *(.jlsp_wn_code)
        *(.jlsp_wn_const)
#endif
#if AUDIO_CVP_THIRD_AT_RAM
        *(.jlsp_tri_code)
        *(.jlsp_tri_const)
#endif
#if AUDIO_ENCODER_AT_RAM
		*(.msbc_enc)
		*(.cvsd_codec)
#endif
#if AUDIO_AAC_AT_RAM
		. = ALIGN(4);
		*(.bt_aac_dec_code)
		*(.bt_aac_dec_sparse_code)
		*(.bt_aac_dec_const)
		*(.bt_aac_dec_sparse_const)
        . = ALIGN(4);
        *(.aac_mem)
        *(.aac_ctrl_mem)
#endif


        . = ALIGN(4);
#if (TCFG_CODE_RUN_RAM_FM_MODE)
        *(.pcm_code)
        *(.pcm_const)
		*(.audio_dec_pcm_code)
		*(.audio_dec_pcm_const)
		*(.stream_code_nor_run)			// 数据流普通输出处理
		*(.mixer_code_nor_run)			// mixer数据流直通输出
		*(.audio_codec_code)			// 解码任务流程
		*(.audio_codec_code_read_file)	// 解码读文件
		*(.audio_src_code_nor_run)		// audio_src运行处理
		*(.src_base_code_nor_run)		// src_base运行处理
		*(.audio_dac_code_nor_run)		// audio_dac普通输出运行处理
		*(.audio_cfifo_code_nor_run)	// audio_cfifo普通运行处理
		*(.audio_track_code)
		*(.audio_track_const)
#endif /*(TCFG_CODE_RUN_RAM_FM_MODE)*/

#if AUDIO_EFFECTS_SURROUND_AT_RAM 
		*(.audio_surround_code)
		*(.audio_surround_const)
		*(.sur_cal_common_code)
		*(.sur_TYPE0_cal_code)
	    *(.sur_TYPE1_cal_code)
		*(.sur_TYPE0_cal_const)
	    *(.sur_TYPE1_cal_const)
		/* *(.sur_LRDRIFT2_cal_code) */
		/* *(.sur_LRDRIFT2_cal_const) */
		/* *(.sur_ROTATE_cal_code) */
		/* *(.sur_ROTATE_cal_const) */
        /* *(.sur_LRDRIFT_cal_code) */
        /* *(.sur_LRDRIFT_cal_const) */
#endif



        . = ALIGN(4);
        media_data_code_end = .;



