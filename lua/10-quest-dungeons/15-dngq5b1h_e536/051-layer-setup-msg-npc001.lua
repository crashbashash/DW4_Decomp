-- first.lua
-- Opening scene when the stage of the quest Trader Hall begins: sets the speakers' names, starts the background
-- sound, fades in and lets the players walk in. A message follows, one of two depending on whether g_intro, set by
-- start.lua, is 1; then the usual camera returns. What g_intro stands for and what the two messages say is not known
-- from here.

-- Speakers' names for the talk windows, kept in globals for this stay. Which character each number belongs to is not
-- known.
mswkNPC001 = "TALKFONT03/font00/I<9>"
mswkNPC027 = "TALKFONT03/font00/I<10>"
mswkNPC028 = "TALKFONT03/font00/I<11>"
mswkNPC029 = "TALKFONT03/font00/I<12>"
mswkNPC030 = "TALKFONT03/font00/I<13>"
mswkNPC031 = "TALKFONT03/font00/I<14>"
mswkNPC032 = "TALKFONT03/font00/I<15>"
mswkNPC033 = "TALKFONT03/font00/I<16>"
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
-- Entrance scene: the camera 'entry' runs while the picture gets light and the players walk in, then stand.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
-- Waits until the scene's camera has started; the same question with !=0 further down waits until it has finished.
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
-- Hides the players' displays and opens a message window without a speaker, its text centred.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
-- State for the message helpers: a plain message, first page, player 1 (number 0) presses the button.
g_talk = "mess"
g_page = 0
g_messPlayerNo = 0
-- Waits until the window is there, has begun to open and has finished opening.
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
-- Both texts are set in another script. g_intro is set by start.lua.
if g_intro == 1 then
    funcOneMessage(mswk61754)
else
    funcOneMessage(mswk61755)
end
-- Closes the window, shows the players' displays again and waits until the window is gone.
be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
-- A second camera move, 'startctrl', leads over to the usual camera; then the players stand ready.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
be:DMrun()
-- Runs at once, not after the scene. ALLON shows every prepared part of the stage's picture; it takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
