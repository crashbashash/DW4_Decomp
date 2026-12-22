-- quest05stop.lua
-- Calls off the quest Trader Hall in the talk with n_digilfm: clears flag 380 (quest under way: Trader Hall), flag
-- 409 (quest act in progress) and the quest's progress flags 571 to 575, and sends the device g_cytrerp2 its power-on
-- sequence.
be:FLGset(571, 0)
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
be:FLGset(409, 0)
be:FLGset(380, 0)
be:FLGset(424, 0)
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
be:SYSctlFlagFolder("CLR", 11)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 7, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 7)
mswk25079 = "TALKFONT02/font00/I<20>"
funcOneMessage(mswk25079)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 7)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
