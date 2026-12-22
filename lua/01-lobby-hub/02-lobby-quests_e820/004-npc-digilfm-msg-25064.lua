-- quest02stop.lua
-- Calls off the quest Undead Yard: clears flag 409 (quest act in progress), flag 377 (quest under way: Undead Yard)
-- and flags 571 and 424, lets the quest giver say a line and powers the device g_cytrerp2 on again.
be:FLGset(409, 0)
be:FLGset(377, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 2, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
mswk25064 = "TALKFONT02/font00/I<267>"
funcOneMessage(mswk25064)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
