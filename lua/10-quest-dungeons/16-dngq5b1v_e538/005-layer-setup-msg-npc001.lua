-- first.lua
-- Opening scene of the quest Trader Hall, run when the stage begins: sets the speakers' names, starts the background
-- sound, fades in and lets the players walk in. A message follows, one of two depending on whether g_intro is 1, then
-- the usual camera returns. g_intro is set by start.lua; what it stands for is not known.

-- Speakers' names for the talk window, in this order: Digi-Elf, PrinceMamemon, Agumon, Veemon, Guilmon, Dorumon,
-- WereGarurumon, BlackWarGreymon. funcOpenMessage uses them.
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
-- From here on a scene: the entrance camera starts, the picture gets light and the players walk in, then stand until
-- the camera is done.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
-- Hides the players' displays and opens the message window.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
-- Tells the talk helpers that this is a message without a speaker, at its first page, with player 1 pressing the
-- button.
g_talk = "mess"
g_page = 0
g_messPlayerNo = 0
-- Three waits: until the window is there, until it has begun to open, and until it has finished opening.
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
-- One page, chosen by g_intro when the script runs. What the two messages say is not known here; the words are in the
-- stage's texts.
if g_intro == 1 then
    funcOneMessage(mswk61754)
else
    funcOneMessage(mswk61755)
end
-- The message is over: the window closes and the players' displays come back.
be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
-- A second camera movement leads to the start; when it is done the usual camera takes over and the players stand
-- ready.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
be:DMrun()
-- Sent at once, not as part of the scene: shows every one of the prepared parts of the stage's picture. ALLON takes
-- no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
