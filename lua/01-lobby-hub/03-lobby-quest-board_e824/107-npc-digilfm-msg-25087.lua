-- quest06stop.lua
-- Calls off the quest Dungeon of Doom when the player chooses to stop it in the talk with Digi-Elf (n_digilfm) number
-- 8 (bML01034.lua to bML01036.lua and bML01039.lua). Clears flag 381 (quest under way), flag 409 (quest act in
-- progress) and flag 424; he regrets it and invites the player to come back.

-- With 409 off, n_digilff_01 can offer the Digi-Lab again.
be:FLGset(409, 0)
be:FLGset(381, 0)
-- Another mark of a quest in progress. No script of this stage asks for it.
be:FLGset(424, 0)
-- The device g_cytrerp2 begins to work again. What it is in the lobby is not known.
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
-- 8 is the number of this Digi-Elf among the copies of n_digilfm.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
mswk25087 = "TALKFONT02/font00/I<574>"
funcOneMessage(mswk25087)
mswk25088 = "TALKFONT02/font00/I<575>"
funcOneMessage(mswk25088)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
-- Brings the players' displays back, which were hidden for the talk.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
