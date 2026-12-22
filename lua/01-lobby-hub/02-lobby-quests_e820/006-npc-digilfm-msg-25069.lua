-- quest03stop.lua
-- Calls off the quest Forbidden Shrine: clears flags 409 (quest act in progress), 378 (quest under way: Forbidden
-- Shrine), 571 and 424 and entry 11 of the flag folder. The quest giver says a line and the device g_cytrerp2 is
-- powered on again.
be:FLGset(409, 0)
be:FLGset(378, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
be:SYSctlFlagFolder("CLR", 11)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 3, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 3)
mswk25069 = "TALKFONT02/font00/I<20>"
funcOneMessage(mswk25069)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 3)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
be:DMrun()
