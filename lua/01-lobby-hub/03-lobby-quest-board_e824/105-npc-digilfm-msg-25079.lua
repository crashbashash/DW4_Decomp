-- quest05stop.lua
-- Calls off the quest Trader Hall when the player chooses to stop it in the talk with Digi-Elf (n_digilfm) number 7
-- (bML01027.lua or bML01029.lua). Clears flag 380 (quest under way), flag 409 (quest act in progress), 424 and 571 to
-- 575, but not flag 388 (the middle of the quest). Takes the Strange Figurine back and shows one last page.

-- The quest's own flags. With 572 off, n_digilff_00 offers the bank again; no script of this stage asks for the
-- others.
be:FLGset(571, 0)
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
-- With 409 off, n_digilff_01 can offer the Digi-Lab again.
be:FLGset(409, 0)
be:FLGset(380, 0)
-- Another mark of a quest in progress. No script of this stage asks for it.
be:FLGset(424, 0)
-- The device g_cytrerp2 begins to work again. What it is in the lobby is not known.
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
-- Takes away key item 11, the Strange Figurine given at the start of the quest.
be:SYSctlFlagFolder("CLR", 11)
-- 7 is the number of this Digi-Elf among the copies of n_digilfm.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 7, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 7)
mswk25079 = "TALKFONT02/font00/I<20>"
funcOneMessage(mswk25079)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 7)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
