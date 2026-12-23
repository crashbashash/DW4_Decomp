-- quest06.lua
-- Starts the quest Dungeon of Doom when the player accepts it in the talk with Digi-Elf (n_digilfm) number 8
-- (bML01032.lua). Sets flag 381 (quest under way) and flag 409 (quest act in progress), clears the flags of the other
-- quests, and he tells of a dungeon with treasure, reached through the gate to the outside world.

-- While 409 is on, n_digilff_01 does not offer the Digi-Lab.
be:FLGset(409, 1)
be:FLGset(381, 1)
-- City gate or lever states. No script of this stage asks for them.
be:FLGset(71, 0)
be:FLGset(72, 0)
-- Another mark of a quest in progress. No script of this stage asks for it.
be:FLGset(424, 1)
-- Closes the Terminal's return gate.
be:SYSsetGateStage("GateOff", -1)
-- Counter 2 remembers which dungeon flags 100 to 299 belong to; it is set back to 0.
be:COUNTERset(2, 0)
-- Flags 571 to 575 belong to the quest Trader Hall. With 572 off, n_digilff_00 offers the bank again.
be:FLGset(571, 0)
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
-- Ends the other quests: 376 to 380 are 'under way', 384 to 388 the middle of each.
be:FLGset(376, 0)
be:FLGset(377, 0)
be:FLGset(378, 0)
be:FLGset(379, 0)
be:FLGset(380, 0)
be:FLGset(384, 0)
be:FLGset(385, 0)
be:FLGset(386, 0)
be:FLGset(387, 0)
be:FLGset(388, 0)
-- Takes away key item 11, the Strange Figurine of the quest Trader Hall.
be:SYSctlFlagFolder("CLR", 11)
-- 8 is the number of this Digi-Elf among the copies of n_digilfm.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 8)
mswk25081 = "TALKFONT02/font00/I<569>"
funcOneMessage(mswk25081)
mswk25082 = "TALKFONT02/font00/I<570>"
funcOneMessage(mswk25082)
mswk25083 = "TALKFONT02/font00/I<571>"
funcOneMessage(mswk25083)
mswk25084 = "TALKFONT02/font00/I<572>"
funcOneMessage(mswk25084)
mswk25085 = "TALKFONT02/font00/I<573>"
funcOneMessage(mswk25085)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 8)
-- Brings the players' displays back, which were hidden for the talk.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
