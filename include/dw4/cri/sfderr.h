/* The error codes of CRI SFD (SFLIB_SetErr): 0xFF00, the module in the next byte, the error in the last. The application gets
 * them through SFD_SetErrFn; MWSFD turns them into messages (MWSFLIB_SfdErrFunc). */
#ifndef DW4_CRI_SFDERR_H
#define DW4_CRI_SFDERR_H

/* module 1, the application's functions: called without a handle or with a free one. Each function has a number of its own. */
#define SFD_ERR_HN(function) (0xFF000100 | (function))
#define SFD_FN_SET_ERR_FN 0x01
#define SFD_FN_GET_ERR_INF 0x02
#define SFD_FN_GET_HN_STAT 0x11
#define SFD_FN_SET_COND 0x12
#define SFD_FN_GET_COND 0x13
#define SFD_FN_GET_MV_INF 0x14
#define SFD_FN_GET_TR_HN 0x17
#define SFD_FN_GET_PLAY_FPS 0x18
#define SFD_FN_GET_PLY_INF 0x19
#define SFD_FN_GET_TMR_INF 0x1A
#define SFD_FN_GET_FPS 0x1B
#define SFD_FN_GET_SOFDEC_HEADER 0x1C
#define SFD_FN_GET_TIME 0x21
#define SFD_FN_OUT_USR_FRM_SYNC 0x22
#define SFD_FN_SET_USR_TIME_FN 0x23
#define SFD_FN_SET_USR_IS_SKIP_FN 0x24
#define SFD_FN_OUT_DISP_SYNC 0x25
#define SFD_FN_IS_DRAW_TIME 0x26
#define SFD_FN_GET_TIME_AFTER_SEEK 0x27
#define SFD_FN_GET_NOW_TIME 0x28
#define SFD_FN_SET_EXT_CLOCK_FN 0x29
#define SFD_FN_UPDATE_TIME 0x2A
#define SFD_FN_DESTROY 0x31
#define SFD_FN_START 0x32
#define SFD_FN_STOP 0x33
#define SFD_FN_GET_WRITE_PTR 0x34
#define SFD_FN_ADD_WRITE_PTR 0x35         /* SFD_TermSupply too */
#define SFD_FN_GET_FRM 0x36
#define SFD_FN_REL_FRM 0x37
#define SFD_FN_EXEC_ONE 0x38
#define SFD_FN_SET_SUPPLY_SJ 0x39
#define SFD_FN_GET_PA_STAT 0x41
#define SFD_FN_PAUSE 0x42
#define SFD_FN_STANDBY 0x43
#define SFD_FN_SET_SPEED 0x44
#define SFD_FN_SET_AUDIO_CH 0x45
#define SFD_FN_SET_VIDEO_CH 0x46
#define SFD_FN_ENTRY_SEEK 0x51
#define SFD_FN_SET_SEEK_POS_TBL 0x52
#define SFD_FN_START_HEAD_ANALY 0x53
#define SFD_FN_IS_HEAD_ANALY_END 0x54
#define SFD_FN_IS_SEEK_ABLE 0x55
#define SFD_FN_CNV_TIME_TO_POS 0x56
#define SFD_FN_CNV_POS_TO_TIME 0x57
#define SFD_FN_SEEK 0x58
#define SFD_FN_SET_FILE_SIZE 0x59
#define SFD_FN_SET_TOT_TIME 0x5A
#define SFD_FN_SET_BYTE_RATE 0x5B
#define SFD_FN_SET_SEEK_POS 0x5C
#define SFD_FN_SET_CONCAT_PLAY 0x61
#define SFD_FN_GET_TIME_PER_FILE 0x62
#define SFD_FN_SET_VIDEO_PTS 0x65
#define SFD_FN_SET_ELEMENT_OUT_SJ 0x71
#define SFD_FN_SET_MPV_COND 0x81
#define SFD_FN_GET_NUM_FRM 0x82
#define SFD_FN_IS_NEXT_FRM_READY 0x83
#define SFD_FN_SET_VIDEO_USR_SJ 0x84
#define SFD_FN_SET_PIC_USR_BUF 0x85
#define SFD_FN_GET_NUM_REMAIN_FRM 0x87
#define SFD_FN_LOCK_FRM 0x88
#define SFD_FN_UNLOCK_FRM 0x89
#define SFD_FN_SET_USR_SJ 0x91
#define SFD_FN_SET_SYSTEM_USR_SJ 0x92
#define SFD_FN_SET_OUT_PAN 0xA1
#define SFD_FN_GET_OUT_PAN 0xA2
#define SFD_FN_SET_OUT_VOL 0xA3
#define SFD_FN_GET_OUT_VOL 0xA4

/* module 2, the player and its time */
#define SFD_ERR_COND_TBL 0xFF000201        /* the default condition table has no end mark */
#define SFD_ERR_RESET 0xFF000202           /* a stop could not make the handle anew */
#define SFD_ERR_NO_BUFWORK 0xFF000204      /* creation without buffer work */
#define SFD_ERR_WORK_SIZE 0xFF000205       /* the handle work is too small */
#define SFD_ERR_NO_FREE_HN 0xFF000206
#define SFD_ERR_FRAME_RATE 0xFF000221      /* a time code with an unknown frame rate */
#define SFD_ERR_AUDIO_STAGNANT 0xFF000222  /* the audio time has stood still too long */

/* module 3, the stream graph */
#define SFD_ERR_TR_GRAPH 0xFF000302        /* the configuration names no module that reads the input */

/* module 4, the buffers and time-stamp queues */
#define SFD_ERR_BUF_UNUSED 0xFF000401
#define SFD_ERR_PCM_OVERRUN 0xFF000406     /* more written to an audio ring than it holds */
#define SFD_ERR_PCM_UNDERRUN 0xFF000407    /* more read from an audio ring than was written */
#define SFD_ERR_SUPPLY_PRM 0xFF000408      /* SFD_SetSupplySj: incomplete parameters */
#define SFD_ERR_SUPPLY_OWN_RING 0xFF000409 /* SFD_SetSupplySj: the handle was created with an input ring */
#define SFD_ERR_RING_SJ 0xFF00040A         /* a ring's stream joint could not be created */
#define SFD_ERR_RING_MOVE 0xFF00040B       /* fewer bytes in the ring than were to be moved */
#define SFD_ERR_RING_SIZE 0xFF00040C       /* a ring no larger than its extra area */
#define SFD_ERR_PTSQUE_FULL 0xFF000421

/* modules 5 to 0xF, the stream modules; NO_IO is an entry the module does not serve */
#define SFD_ERR_INPUT_NO_READ 0xFF000501
#define SFD_ERR_USER_OUT_NO_IO 0xFF000601
#define SFD_ERR_USER_OUT_NO_BUF 0xFF000602 /* user outputs in a stream graph without a user buffer */
#define SFD_ERR_VIDEO_OUT_NO_WRITE 0xFF000701
#define SFD_ERR_AUDIO_OUT_NO_IO 0xFF000A01

#define SFD_ERR_ADXT_NO_IO 0xFF000C03
#define SFD_ERR_ADXT_CREATE 0xFF000C04
#define SFD_ERR_ADXT_SJ 0xFF000C05
#define SFD_ERR_ADXT_PARA 0xFF000C06       /* SFD_SetAdxtPara was not called */
#define SFD_ERR_ADXT_OTHER 0xFF000C07      /* an ADXT error besides the next two */
#define SFD_ERR_ADXT_SHRTBUF 0xFF000C08    /* ADXT_ERR_SHRTBUF */
#define SFD_ERR_ADXT_SNDBLK 0xFF000C09     /* ADXT_ERR_SNDBLK */
#define SFD_ERR_ADXT_ALIGN 0xFF000C0A      /* no position where the ADX blocks start */

#define SFD_ERR_MPS_INIT 0xFF000D01
#define SFD_ERR_MPS_DECHD 0xFF000D03
#define SFD_ERR_MPS_PKETHD 0xFF000D06
#define SFD_ERR_MPS_CREATE 0xFF000D08
#define SFD_ERR_MPS_SETERRFN 0xFF000D09
#define SFD_ERR_MPS_DESTROY 0xFF000D0A
#define SFD_ERR_MPS_NO_IO 0xFF000D0B
#define SFD_ERR_MPS_SEEK 0xFF000D0D        /* the headers kept for a seek do not parse */
#define SFD_ERR_MPS_PKET_SIZE 0xFF000D0E   /* a packet shorter than its header */

#define SFD_ERR_MPV_INIT 0xFF000F01
#define SFD_ERR_MPV_DECPICATR 0xFF000F04
#define SFD_ERR_MPV_GETPICATR 0xFF000F05
#define SFD_ERR_MPV_DECFRM 0xFF000F06
#define SFD_ERR_MPV_SKIPFRM 0xFF000F07
#define SFD_ERR_MPV_CREATE 0xFF000F0A
#define SFD_ERR_MPV_SETERRFN 0xFF000F0B
#define SFD_ERR_MPV_DESTROY 0xFF000F0C
#define SFD_ERR_MPV_NO_WRITE 0xFF000F0D
#define SFD_ERR_FRM_NOT_OUT 0xFF000F0E     /* a frame given back that was not handed out */
#define SFD_ERR_FRM_NOT_CURRENT 0xFF000F0F /* a frame given back that is not the last one handed out */
#define SFD_ERR_MPV_SETCOND 0xFF000F12
#define SFD_ERR_MPV_CACHE_MODE 0xFF000F13  /* MPV_Init found the wrong cache mode */
#define SFD_ERR_MPV_PARA 0xFF000F15        /* SFD_SetMpvPara: no frame buffers, or more than 16 */
#define SFD_ERR_MPV_BITRATE 0xFF000F16
#define SFD_ERR_PIC_SIZE 0xFF000F17        /* the picture is larger than the handle was created for */
#define SFD_ERR_FRM_SIZE 0xFF000F18        /* the picture does not fit the frame buffers */
#define SFD_ERR_SEEK_SHC 0xFF000F1B        /* the sequence header kept for a seek does not parse */
#define SFD_ERR_VIDEO_BUF_SMALL 0xFF000F1C /* the video ring is full and holds no whole picture */
#define SFD_ERR_PICUSR_NUM 0xFF000F1D      /* fewer picture user data buffers than frames need */
#define SFD_ERR_LOCK_FRM 0xFF000F30
#define SFD_ERR_UNLOCK_FRM 0xFF000F31
#define SFD_ERR_SCEMPEG 0xFF000F40         /* Sony's decoder reported an error (SFD_GetSceErrMessage) */

#endif
