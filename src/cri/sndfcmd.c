/* CRI SNDF: the calls that queue messages for a channel, for the driver as a whole or for a sound effect. What each
 * message does is said at its name in cri_sndf.h. Most of these calls refuse to run while another one is entering its
 * command. The game calls SNDF_SendControl and SNDF_SetMasterParam only. */
#include "dw4/cri/sndf.h"

#define SNDF_SOUND_CHANNEL_MASK 0x3F
#define SNDF_MSG_SLOT 0xAE    /* messages from this status on take a sound slot */

/* Queues a message for every channel. Its status byte has to come first in memory. */
int sndf_SendMessage(unsigned int message)
{
    SndfContext *ctx = sndf_ctx;
    int result;

    if (ctx->sending != 0) {
        return SNDF_ERR_MSG_BUSY;
    }
    ctx->sending = -1;
    if (!(message & SNDF_MSG_STATUS)) {
        sndf_ctx->sending = 0;
        return SNDF_ERR_MSG;
    }
    result = sndf_PushCommand(SNDF_QUEUE_MSG, SNDF_ALL_PORTS, 0, 0, SNDF_SWAP32(message), 0);
    sndf_ctx->sending = 0;
    return result;
}

/* The same for one channel. */
int SNDF_SendChMessage(unsigned int channel, unsigned int message)
{
    SndfContext *ctx = sndf_ctx;
    int result;

    if (ctx->sending != 0) {
        return SNDF_ERR_MSG_BUSY;
    }
    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_PRM;
    }
    ctx->sending = -1;
    if (!(message & SNDF_MSG_STATUS)) {
        sndf_ctx->sending = 0;
        return SNDF_ERR_MSG;
    }
    result = sndf_PushCommand(SNDF_QUEUE_MSG, channel, 0, 0, SNDF_SWAP32(message), 0);
    sndf_ctx->sending = 0;
    return result;
}

/* Queues a message for one channel, made of its parts: a kind from 8 to 13, as the upper half of a MIDI status byte, and MIDI's two data
 * bytes, 0 to 127. The status becomes 0xA8 to 0xAD. */
int SNDF_SendVoiceMessage(unsigned int channel, unsigned int kind, unsigned int data1, unsigned int data2)
{
    SndfContext *ctx = sndf_ctx;
    int result;

    if (ctx->sending != 0) {
        return SNDF_ERR_MSG_BUSY;
    }
    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_PRM;
    }
    if (kind - 8 >= 6) {  /* below 8 it wraps round: 8 to 13 are allowed */
        return SNDF_ERR_MSG;
    }
    if (data1 >= 128) {
        return SNDF_ERR_MSG;
    }
    if (data2 >= 128) {
        return SNDF_ERR_MSG;
    }
    ctx->sending = -1;
    result = sndf_PushCommand(SNDF_QUEUE_MSG, channel, 0, 0, ((kind | 0xA0) << 24) | (data1 << 16) | (data2 << 8), 0);
    sndf_ctx->sending = 0;
    return result;
}

/* Sends one of the messages for the output or for a channel's song, with the value put in: 0 to 127, -64 to 63 or, for
 * SNDF_MSG_SKIP_SILENT and SNDF_MSG_KEEP_SILENT, the number of a part from 1 to 16. */
int SNDF_SendControl(unsigned int channel, unsigned int cmd, int value)
{
    unsigned int message = cmd;
    int mode;

    if (cmd & 0xFF0000) {  /* the messages with a zero here are complete */
        switch (cmd) {
        case SNDF_MSG_MASTER_VOLUME:
        case SNDF_MSG_VOLUME:
        case SNDF_MSG_FADE_IN:
        case SNDF_MSG_FADE_OUT:
        case SNDF_MSG_TONE_VOLUME:
            message = cmd + SNDF_VALUE(value);
            break;
        case SNDF_MSG_VOLUME_OFFSET:
        case SNDF_MSG_TRANSPOSE:
        case SNDF_MSG_TONE_VOLUME_OFFSET:
            message = cmd + SNDF_SIGNED_VALUE(value);
            break;
        case SNDF_MSG_SKIP_SILENT:
        case SNDF_MSG_KEEP_SILENT:
            message = cmd + (((value - 1) & 0xF) << 8);
            break;
        case SNDF_MSG_PAUSE:
        case SNDF_MSG_RESUME:
            break;
        default:
            return SNDF_ERR_MSG;
        }
    }
    /* SNDF_SetSoundPosition needs the output mode here too. */
    switch (cmd) {
    case SNDF_MSG_MONO:
        sndf_ctx->mode = SNDF_MODE_MONO;
        break;
    case SNDF_MSG_STEREO:
        sndf_ctx->mode = SNDF_MODE_STEREO;
        break;
    case SNDF_MSG_SURROUND:
        sndf_ctx->mode = SNDF_MODE_SURROUND;
        break;
    }
    return sndf_PushCommand(SNDF_QUEUE_MSG, channel, 0, 0, message, 0);
}

/* Sends a MIDI control change to a part, 1 to 16, of a channel's song. A pitch in cents goes out as two messages, the
 * whole semitones and then the rest. */
int SNDF_SendCtrlChange(int channel, int part, unsigned int cmd, int value)
{
    unsigned int base = ((part - 1) & 0xF) << 24;
    unsigned int message = base + cmd;
    int result;

    if (cmd != 0) {
        switch (cmd) {
        case SNDF_MSG_PART_NOTES_OFF:
            break;
        case SNDF_MSG_PART_VOLUME:
        case SNDF_MSG_PART_REVERB:
        case SNDF_MSG_PART_VOLUME_NEXT:
        case SNDF_MSG_PART_REVERB_NEXT:
            message += SNDF_VALUE(value);
            break;
        case SNDF_MSG_TONE_VOLUME_OFFSET:
        case SNDF_MSG_PART_PAN:
        case SNDF_MSG_PART_PAN_NEXT:
            message += SNDF_SIGNED_VALUE(value);
            break;
        case SNDF_MSG_PART_PITCH_NEXT:
            result = sndf_PushCommand(SNDF_QUEUE_MSG, channel & 0xFFFF, 0, 0,
                                      SNDF_VALUE(SNDF_SEMITONES(value)) + base + SNDF_MSG_PART_SEMITONES_NEXT, 0);
            if (result != 0) {
                return result;
            }
            message = SNDF_VALUE(SNDF_SEMITONE_REST_MUL(value)) + base + SNDF_MSG_PART_FINE_PITCH_NEXT;
            break;
        case SNDF_MSG_PART_PITCH:
            result = sndf_PushCommand(SNDF_QUEUE_MSG, channel & 0xFFFF, 0, 0,
                                      SNDF_VALUE(SNDF_SEMITONES(value)) + base + SNDF_MSG_PART_SEMITONES, 0);
            if (result != 0) {
                return result;
            }
            message = SNDF_VALUE(SNDF_SEMITONE_REST_MUL(value)) + base + SNDF_MSG_PART_FINE_PITCH;
            break;
        default:
            return SNDF_ERR_MSG;
        }
    }
    return sndf_PushCommand(SNDF_QUEUE_MSG, channel & 0xFFFF, 0, 0, message, 0);
}

/* Chooses the reverb of everything: `value` is the number of a bank * 256 + that of one of its presets, or
 * SNDF_REVERB_OFF. The bank goes out first and is only noted; the preset makes it happen. */
int SNDF_SetMasterParam(unsigned int kind, unsigned int value)
{
    unsigned int message;
    int result;

    if (kind != SNDF_MSG_REVERB) {
        return SNDF_ERR_MSG;
    }
    message = (value & SNDF_VALUE_BITS) + SNDF_MSG_REVERB_BANK;
    result = sndf_SendMessage(SNDF_SWAP32(message));
    if (result != 0) {
        return result;
    }
    message = SNDF_VALUE(value) + kind;
    return sndf_SendMessage(SNDF_SWAP32(message));
}

/* Chooses, sets or plays one of the 16 curve sounds. `kind` is the message, `id` the sound from 0 to 15. */
int SNDF_SetCurveSound(unsigned int id, unsigned int kind, unsigned int value)
{
    unsigned int idBits = (id & 0xF) << 16;
    unsigned int message = idBits + kind;
    int result;

    switch (kind) {
    case SNDF_MSG_CURVE_SOUND:
        /* `value` is the number of a bank * 256 + that of one of its curve sounds; the bank goes out first. */
        message = idBits + (value & SNDF_VALUE_BITS) + SNDF_MSG_CURVE_BANK;
        result = sndf_SendMessage(SNDF_SWAP32(message));
        if (result != 0) {
            return result;
        }
        message = idBits + SNDF_VALUE(value) + kind;
        break;
    case SNDF_MSG_CURVE_VOLUME:
        message += SNDF_VALUE(value);
        break;
    case SNDF_MSG_CURVE_PAN:
    case SNDF_MSG_CURVE_SEMITONES:
    case SNDF_MSG_CURVE_FINE_PITCH:
        message += SNDF_SIGNED_VALUE(value);
        break;
    case SNDF_MSG_CURVE_VALUE:
        /* 0 to 255, but a message holds seven bits: the eighth goes above the sound's number, as 0x00100000. */
        message += SNDF_VALUE(value) + ((value & 0x80) << 13);
        break;
    default:
        return SNDF_ERR_MSG;
    }
    return sndf_SendMessage(SNDF_SWAP32(message));
}

/* Gives a sound effect a slot and a voice, still silent, and returns its id for the calls below, or a value below 0.
 * `message` names the sound as the bank does, its number after the status and group bytes; `twoVoices` is not 0 for a
 * sound that grows wide as it comes near. A message with a status below 0xAE, as SNDF_SendSoundControl sends, is no
 * sound: it takes no slot and gives 0. */
int SNDF_PrepareSound(unsigned int message, int twoVoices)
{
    SndfContext *ctx = sndf_ctx;
    int id = -1;
    int result;
    int i;

    if (ctx->sending != 0) {
        return SNDF_ERR_BUSY;
    }
    ctx->sending = -1;
    if ((message & 0xFF) >= SNDF_MSG_SLOT) {
        for (i = 0; i < SNDF_MAX_SLOT; i++) {
            if (sndf_ctx->slots[i].used == 0) {
                id = i + 1;
                sndf_ctx->slots[i].used = 1;
                break;
            }
        }
    } else {
        id = 0;
    }
    if (id >= 0) {
        result = sndf_PushCommand(SNDF_QUEUE_SOUND, SNDF_ALL_PORTS, SNDF_SOUND_PREPARE, id, message, twoVoices);
    } else {
        result = SNDF_ERR_SOUND;
    }
    if (result == 0) {
        result = id;
    }
    sndf_ctx->sending = 0;
    return result;
}

/* Lets a prepared sound be heard. */
int SNDF_PlaySound(int id)
{
    SndfContext *ctx = sndf_ctx;
    int result;

    if (ctx->sending != 0) {
        return SNDF_ERR_BUSY;
    }
    ctx->sending = -1;
    if ((unsigned int)(id - 1) < SNDF_MAX_SLOT) {
        result = sndf_PushCommand(SNDF_QUEUE_SOUND, SNDF_ALL_PORTS, SNDF_SOUND_PLAY, id, 0, 0);
    } else {
        result = SNDF_ERR_SOUND;
    }
    sndf_ctx->sending = 0;
    return result;
}

/* Stops a sound; it dies away as its tone says. */
int SNDF_StopSound(int id)
{
    SndfContext *ctx = sndf_ctx;
    int result;

    if (ctx->sending != 0) {
        return SNDF_ERR_BUSY;
    }
    ctx->sending = -1;
    if ((unsigned int)(id - 1) < SNDF_MAX_SLOT) {
        result = sndf_PushCommand(SNDF_QUEUE_SOUND, SNDF_ALL_PORTS, SNDF_SOUND_STOP, id, 0, 0);
    } else {
        result = SNDF_ERR_SOUND;
    }
    sndf_ctx->sending = 0;
    return result;
}

/* Places a sound around the listener. `angle`: 0 degrees in front, 90 right, 180 behind. `distance`: full volume up to
 * 63, silent from 255 on. */
int SNDF_SetSoundPosition(int id, unsigned short angle, unsigned short distance)
{
    SndfContext *ctx = sndf_ctx;
    int result;
    int halfangle;
    int pan;
    int clampedDistance;

    if (ctx->sending != 0) {
        return SNDF_ERR_BUSY;
    }
    ctx->sending = -1;
    /* The IOP counts places two degrees apart, from the left: 0 left, 45 in front, 90 right, 135 behind. */
    halfangle = (angle % 360) >> 1;
    pan = halfangle + 45;
    if (pan >= 180) {
        pan = halfangle - 135;
    }
    if (sndf_ctx->mode == SNDF_MODE_SURROUND) {
        pan = sndf_pan_remap[pan];
    }
    clampedDistance = distance < 256 ? distance : 255;
    if ((unsigned int)(id - 1) < SNDF_MAX_SLOT) {
        result = sndf_PushCommand(SNDF_QUEUE_SOUND, SNDF_ALL_PORTS, SNDF_SOUND_POSITION, id, pan, clampedDistance);
    } else {
        result = SNDF_ERR_REFUSED;
    }
    sndf_ctx->sending = 0;
    return result;
}

/* Stops sound effects or sets their volume. `kind` is the message; the volume of a channel from 16 on is that of every
 * channel. */
int SNDF_SendSoundControl(unsigned int channel, unsigned int kind, unsigned int value)
{
    unsigned int message = (channel & SNDF_SOUND_CHANNEL_MASK) + kind;

    switch (kind) {
    case SNDF_MSG_STOP_SOUNDS:
    case SNDF_MSG_STOP_CHANNEL_SOUNDS:
        break;
    case SNDF_MSG_SOUND_VOLUME:
        message += SNDF_VALUE(value);
        break;
    default:
        return SNDF_ERR_REFUSED;
    }
    return SNDF_PrepareSound(SNDF_SWAP32(message), 0);
}

/* Moves a sound's pitch away from its own by `cents`. */
int SNDF_SetSoundPitch(int id, int cents)
{
    SndfContext *ctx = sndf_ctx;
    int result;

    if (ctx->sending != 0) {
        return SNDF_ERR_BUSY;
    }
    ctx->sending = -1;
    if ((unsigned int)(id - 1) < SNDF_MAX_SLOT) {
        result = sndf_PushCommand(SNDF_QUEUE_SOUND, SNDF_ALL_PORTS, SNDF_SOUND_PITCH, id,
                                  SNDF_SEMITONES(cents), SNDF_SEMITONE_REST(cents));
    } else {
        result = SNDF_ERR_SOUND;
    }
    sndf_ctx->sending = 0;
    return result;
}

