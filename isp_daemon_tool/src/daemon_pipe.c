
#define CLOG_OUTPUT_LVL CLOG_LVL_DEBUG
#define CLOG_TAG "pipe"

#include "daemon_module.h"
#include "daemon_pipe.h"
#include "cvi_isp.h"

extern int g_main_loop_run;
static struct module_pipe_t *pdaemon_pipe;

static int create_normal_boot_pipe(int pipe_id, struct module_pipe_t *daemon_pipe, daemon_pipe_cfg_t *p_cfg)
{
	struct module_t module;

	memset(&module, 0, sizeof(struct module_t));

	module.name = "video_src";
	module.pipe_id = pipe_id;
	module.module_cfg = p_cfg;
	module.fun = video_src_fun;
	module_pipe_add(daemon_pipe, &module);

	//module.name = "empty_module";
	//module.pipe_id = pipe_id;
	//module.fun = empty_module_fun;
	//module_pipe_add(daemon_pipe, &module);
	//return 0;

#ifdef ENABLE_TEAISP_PQ
	if (p_cfg->video_pipe_cfg.enable_teaisp_pq) {
		module_teaisp_pq_cfg_t *teaisp_pq_cfg =
			(module_teaisp_pq_cfg_t *)calloc(1, sizeof(module_teaisp_pq_cfg_t));

		snprintf(teaisp_pq_cfg->model_path, MAX_PATH_LEN, "%s",
			p_cfg->teaisp_pq_model_path);
		module.name = "teaisp_pq";
		module.pipe_id = pipe_id;
		module.module_cfg = teaisp_pq_cfg;
		module.fun = teaisp_pq_fun;
		module_pipe_add(daemon_pipe, &module);
	}
#endif
#ifdef ENABLE_FACE_AE
	if (p_cfg->video_pipe_cfg.enable_face_ae) {
		module_face_ae_cfg_t *face_ae_cfg =
			(module_face_ae_cfg_t *)calloc(1, sizeof(module_face_ae_cfg_t));

		snprintf(face_ae_cfg->model_path, MAX_PATH_LEN, "%s",
			p_cfg->teaisp_faceae_model_path);
		module.name = "face_ae";
		module.pipe_id = pipe_id;
		module.module_cfg = face_ae_cfg;
		module.fun = face_ae_fun;
		module_pipe_add(daemon_pipe, &module);
	}
#endif

	if (p_cfg->video_pipe_cfg.enable_isp_info_osd) {
		module.name = "osd";
		module.pipe_id = pipe_id;
		module.fun = osd_fun;
		module_pipe_add(daemon_pipe, &module);
	}

	module_venc_cfg_t *venc_cfg =
		(module_venc_cfg_t *)calloc(1, sizeof(module_venc_cfg_t));

	venc_cfg->width = p_cfg->src_width;
	venc_cfg->height = p_cfg->src_height;
	venc_cfg->pixel_format = VI_PIXEL_FORMAT;
	snprintf(venc_cfg->codec, MAX_CODEC_LEN, "%s", p_cfg->video_pipe_cfg.codec);
	venc_cfg->vc_cfg = p_cfg->video_pipe_cfg.st_vc_cfg;
	venc_cfg->enable_dump_boot_video = p_cfg->enable_dump_boot_video;

	module.name = "venc";
	module.pipe_id = pipe_id;
	module.fun = venc_fun;
	module.module_cfg = venc_cfg;
	module_pipe_add(daemon_pipe, &module);

	module.name = "rtsp";
	module.pipe_id = pipe_id;
	if (p_cfg->rtsp_server_select == 3) {
		module_rtsp3_cfg_t *rtsp3_cfg =
			(module_rtsp3_cfg_t *)calloc(1, sizeof(module_rtsp3_cfg_t));

		rtsp3_cfg->rtsp_port = p_cfg->rtsp_port;
		rtsp3_cfg->width = p_cfg->src_width;
		rtsp3_cfg->height = p_cfg->src_height;
		snprintf(rtsp3_cfg->codec, MAX_CODEC_LEN, "%s", p_cfg->video_pipe_cfg.codec);

		module.module_cfg = rtsp3_cfg;
		module.fun = cvi_rtsp3_fun;
	} else {
		module_rtsp_cfg_t *rtsp_cfg =
			(module_rtsp_cfg_t *)calloc(1, sizeof(module_rtsp_cfg_t));

		rtsp_cfg->rtsp_port = p_cfg->rtsp_port;
		rtsp_cfg->max_buf_size = p_cfg->rtsp_max_buf_size;
		rtsp_cfg->bitrate = p_cfg->video_pipe_cfg.st_vc_cfg.st_rc_attr.BitRate;
		snprintf(rtsp_cfg->codec, MAX_CODEC_LEN, "%s", p_cfg->video_pipe_cfg.codec);
		module.module_cfg = rtsp_cfg;
		module.fun = cvi_rtsp_fun;
	}

	module_pipe_add(daemon_pipe, &module);
	return 0;
}

static int create_fastboot_pipe(int pipe_id, struct module_pipe_t *daemon_pipe, daemon_pipe_cfg_t *p_cfg)
{
	struct module_t module;

	memset(&module, 0, sizeof(struct module_t));

	module_venc_fastboot_cfg_t *venc_fastboot_cfg =
		(module_venc_fastboot_cfg_t *)calloc(1, sizeof(module_venc_fastboot_cfg_t));

	venc_fastboot_cfg->dev_num = p_cfg->dev_num;
	snprintf(venc_fastboot_cfg->codec, MAX_CODEC_LEN, "%s", p_cfg->video_pipe_cfg.codec);

	module.name = "venc_fastboot";
	module.pipe_id = pipe_id;
	module.module_cfg = venc_fastboot_cfg;
	module.fun = venc_fun_fastboot;
	module_pipe_add(daemon_pipe, &module);

	module.name = "rtsp";
	module.pipe_id = pipe_id;
	if (p_cfg->rtsp_server_select == 3) {
		module_rtsp3_cfg_t *rtsp3_cfg =
			(module_rtsp3_cfg_t *)calloc(1, sizeof(module_rtsp3_cfg_t));

		rtsp3_cfg->rtsp_port = p_cfg->rtsp_port;
		rtsp3_cfg->width = p_cfg->src_width;
		rtsp3_cfg->height = p_cfg->src_height;
		snprintf(rtsp3_cfg->codec, MAX_CODEC_LEN, "%s", p_cfg->video_pipe_cfg.codec);

		module.module_cfg = rtsp3_cfg;
		module.fun = cvi_rtsp3_fun;
	} else {
		module_rtsp_cfg_t *rtsp_cfg =
			(module_rtsp_cfg_t *)calloc(1, sizeof(module_rtsp_cfg_t));

		rtsp_cfg->rtsp_port = p_cfg->rtsp_port;
		rtsp_cfg->max_buf_size = p_cfg->rtsp_max_buf_size;
		rtsp_cfg->bitrate = p_cfg->video_pipe_cfg.st_vc_cfg.st_rc_attr.BitRate;
		snprintf(rtsp_cfg->codec, MAX_CODEC_LEN, "%s", p_cfg->video_pipe_cfg.codec);
		module.module_cfg = rtsp_cfg;
		module.fun = cvi_rtsp_fun;
	}

	module_pipe_add(daemon_pipe, &module);
	return 0;
}

int create_pipe(daemon_pipe_cfg_t *p_cfg)
{
	int ret = 0;
	struct module_t module;

	memset(&module, 0, sizeof(struct module_t));

	if (p_cfg->raw_replay_enable) {
		p_cfg->dev_num = 1;
	}

	pdaemon_pipe = (struct module_pipe_t *)calloc(
		p_cfg->dev_num, sizeof(struct module_pipe_t));
	for (int i = 0; i < p_cfg->dev_num; i++) {
		clog_i("create pipe: %d, %d\n", i, p_cfg[i].video_pipe_cfg.chn);
		pdaemon_pipe[i].pipe_cfg = &p_cfg[i];

		if (p_cfg->is_fastboot_mode == 0) {
			create_normal_boot_pipe(i, &pdaemon_pipe[i], &p_cfg[i]);
		} else {
			create_fastboot_pipe(i, &pdaemon_pipe[i], &p_cfg[i]);
		}

		ret = module_pipe_init(&pdaemon_pipe[i]);

		if (ret != 0) {
			clog_e("craete pipe: %d fail!\n", i);
			return ret;
		}
		//sleep(1); // wait for frame ready
		//module_pipe_start(&pdaemon_pipe[i]);
	}

#define __WAIT_FRAME_MAX_CONT (30) // the bypass frame num by isp
	int wait_frame_cont = 0;

	do {
		if (g_main_loop_run == 0 ||
			p_cfg[0].enable_dump_boot_video) {
			break;
		}
		ret = CVI_ISP_GetVDTimeOut(0, ISP_VD_BE_END,
					   DAEMON_TIMEOUT_MS * 2);
		if (ret == 0) {
			wait_frame_cont++;
		} else {
			clog_w("wait vi working timeout, go on wait...\n");
		}
	} while (wait_frame_cont < __WAIT_FRAME_MAX_CONT);

	if (wait_frame_cont >= __WAIT_FRAME_MAX_CONT) {
		clog_i("wait vi working done!\n"); // for auto test, don't modify
	}

	for (int i = 0; i < p_cfg->dev_num; i++) {
		module_pipe_start(&pdaemon_pipe[i]);
	}

	return 0;
}

int destroy_pipe(daemon_pipe_cfg_t *p_cfg)
{
	for (int i = 0; i < p_cfg->dev_num; i++) {
		clog_i("destroy pipe: %d\n", i);
		module_pipe_stop(&pdaemon_pipe[i]);
		module_pipe_deinit(&pdaemon_pipe[i]);
		module_pipe_destroy(&pdaemon_pipe[i]);
	}

	free(pdaemon_pipe);
	pdaemon_pipe = NULL;

	return 0;
}
