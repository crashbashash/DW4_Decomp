-- quest01stop.lua
-- Calls off the quest Barbarian Cave: clears flag 409 (quest act in progress), flag 376 (quest under way: Barbarian
-- Cave) and flags 571 and 424, lets the quest giver say a line and powers the device g_cytrerp2 on again.
be:FLGset(409, 0)
be:FLGset(376, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
mswk25040 = "TALKFONT02/font00/I<261>"
funcOneMessage(mswk25040)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
be:DMrun()
