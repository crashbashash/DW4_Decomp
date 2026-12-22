-- quest04stop.lua
-- Calls off the quest Captive Dungeon: clears flag 409 (quest act in progress), flag 379 (quest under way: Captive
-- Dungeon) and flags 571 and 424, lets the quest giver say a line and powers the device g_cytrerp2 on again.
be:FLGset(409, 0)
be:FLGset(379, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 4, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 4)
mswk25074 = "TALKFONT02/font00/I<27>"
funcOneMessage(mswk25074)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 4)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
be:DMrun()
