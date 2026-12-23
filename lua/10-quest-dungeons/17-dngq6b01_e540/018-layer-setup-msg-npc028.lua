-- first.lua
-- Runs when the stage begins, after start.lua: sets three speakers' names for the talks, forbids the Gate Disk,
-- starts the dungeon's background sound and plays the opening scene, in which the players walk in and a message is
-- shown. Then the usual camera, displays and music take over.

-- Names shown as the speaker in talks (TALKFONT03). Which person each number stands for is not shown here; the stage
-- has Girumon, Dorumon and Agumon.
mswkNPC028 = "TALKFONT03/font00/I<9>"
mswkNPC030 = "TALKFONT03/font00/I<10>"
mswkNPC031 = "TALKFONT03/font00/I<11>"
-- Helper from func.lua; by its name it sets up the players' status. Its exact work is not shown here.
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
-- 1: the players cannot use the Gate Disk in this dungeon.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
-- g_000bcaps is the backup chip a fallen player leaves; all copies of it vanish at the start.
be:sd("MODELCTRL", "g_000bcaps", -1, "SQ_ERAS")
-- Gets the opening music QS_START ready but holds it; it is let go when the message window is open.
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_START")
-- Waits while the sound still reports ready from before, then until it is ready again, that is, until the new music
-- is loaded.
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "==1")
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
-- The entry camera: the picture becomes light and the players walk in, then stand.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry", 60)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
-- Hides the players' displays and opens the message window, with its text centred.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
-- State for the message window: a message without a speaker, first page, player 1. The exact use of these globals is
-- in the helpers.
g_talk = "mess"
g_page = 0
g_messPlayerNo = 0
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
-- The window is open: the held music QS_START begins.
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_START")
-- Shows one page and waits for a button. mswk61076 says: Dungeon of Doom / Quest start! / Find a treasure.
funcOneMessage(mswk61076)
be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
-- A second scene camera, startctrl, leads over to the usual camera; then the players stand ready and the quest's
-- music QS_THEME begins.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 30)
be:DMrun()
-- ALLON shows every one of the prepared parts of the stage's picture; it takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
-- Takes the loading picture away and makes all layers visible, while the scene above is starting.
funcFirstLayerSet()
