-- quest03stop.lua
-- Calls off the quest Forbidden Shrine, when the player chooses so in the talk with the quest giver (bML01021):
-- clears flags 409, 571 and 424 (quest act in progress) and 378 (quest under way: Forbidden Shrine) and takes the
-- figurine back. The quest giver says a line, and the device g_cytrerp2 gets its power again.
be:FLGset(409, 0)
be:FLGset(378, 0)
-- With 571 off, the first Digi-Elf (n_digilff 0), the Call Keeper, offers to call friends again.
be:FLGset(571, 0)
-- With 424 off, the exit to stage stagML02 (mate01.lua) is open again; g_cytrerp2 below is powered by the same flag.
be:FLGset(424, 0)
-- Takes away key item 11, the offering: the figurine that quest03.lua gave for the shrine.
be:SYSctlFlagFolder("CLR", 11)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 3, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 3)
mswk25069 = "TALKFONT02/font00/I<20>"
funcOneMessage(mswk25069)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 3)
-- The players' displays, hidden during the talk, come back.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
be:DMrun()
