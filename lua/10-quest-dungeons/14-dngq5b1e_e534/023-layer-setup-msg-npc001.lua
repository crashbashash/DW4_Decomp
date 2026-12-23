-- first.lua
-- Opening scene when the stage begins: sets the speakers' names, starts the background sound, fades in and lets the
-- players walk in. A message follows, one of two depending on whether g_intro, which start.lua sets, is 1; then the
-- usual camera returns. What the two messages say is not known here.

-- Names of eight speakers for the talk window. Which name belongs to which Digimon of the plaza is not known here.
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
-- The scene: the entrance camera starts, the picture turns light and the players walk in, then stand.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
-- Waits until the entrance camera has finished; then the players' displays are hidden and the message window opens.
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
-- Values for the talk helpers: a message without a speaker, first page, player 1 (number 0).
g_talk = "mess"
g_page = 0
g_messPlayerNo = 0
-- Three waits in a row: until the window is there, until it begins to open, and until it has finished opening.
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
-- g_intro chooses the message. It is a global of this visit, not a saved flag; its exact meaning is not known here.
if g_intro == 1 then
    funcOneMessage(mswk61754)
else
    funcOneMessage(mswk61755)
end
-- The window closes and the players' displays come back.
be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
-- A second scene camera leads over to play: the script waits until it has started and then until it has ended.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "startctrl")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
be:DMrun()
-- Sent at once, not at the end of the scene: shows every part of the stage's picture. ALLON takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
-- Also at once: takes the loading picture away and makes all layers visible.
funcFirstLayerSet()
