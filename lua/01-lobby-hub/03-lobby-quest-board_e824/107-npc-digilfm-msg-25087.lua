-- quest06stop.lua
-- Calls off the quest Dungeon of Doom in the talk with n_digilfm: clears flag 381 (quest under way: Dungeon of Doom),
-- flag 409 (quest act in progress) and flag 424, and sends the device g_cytrerp2 its power-on sequence.
be:FLGset(409, 0)
be:FLGset(381, 0)
be:FLGset(424, 0)
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
mswk25087 = "TALKFONT02/font00/I<574>"
funcOneMessage(mswk25087)
mswk25088 = "TALKFONT02/font00/I<575>"
funcOneMessage(mswk25088)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
