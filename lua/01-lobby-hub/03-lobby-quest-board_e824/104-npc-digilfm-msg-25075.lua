-- quest05.lua
-- Starts the quest Trader Hall when the player accepts it in the talk with Digi-Elf (n_digilfm) number 7
-- (bML01025.lua or bML01026.lua). Sets its flags, 380 (quest under way) and 409 (quest act in progress) among them,
-- clears those of the other quests, and gives the party the Strange Figurine, the first thing to exchange in the
-- dungeon.

-- Flags 571 to 575 belong to this quest. While 572 is on, n_digilff_00 does not offer the bank; no script of this
-- stage asks for the others.
be:FLGset(571, 1)
be:FLGset(572, 1)
be:FLGset(573, 1)
be:FLGset(574, 1)
be:FLGset(575, 1)
-- City gate or lever states. No script of this stage asks for them.
be:FLGset(71, 0)
be:FLGset(72, 0)
-- While 409 is on, n_digilff_01 does not offer the Digi-Lab.
be:FLGset(409, 1)
be:FLGset(380, 1)
-- Another mark of a quest in progress. No script of this stage asks for it.
be:FLGset(424, 1)
-- Closes the Terminal's return gate.
be:SYSsetGateStage("GateOff", -1)
-- Key item 11, the offering: the Strange Figurine announced below.
be:SYSctlFlagFolder("SET", 11)
-- Counter 2 remembers which dungeon flags 100 to 299 belong to; it is set back to 0.
be:COUNTERset(2, 0)
-- Ends the other quests: 376 to 379 and 381 are 'under way', 384 to 387 and 389 the middle of each.
be:FLGset(376, 0)
be:FLGset(377, 0)
be:FLGset(378, 0)
be:FLGset(379, 0)
be:FLGset(381, 0)
be:FLGset(384, 0)
be:FLGset(385, 0)
be:FLGset(386, 0)
be:FLGset(387, 0)
be:FLGset(389, 0)
-- 7 is the number of this Digi-Elf among the copies of n_digilfm.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 7, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 7)
mswk25075 = "TALKFONT02/font00/I<564>"
funcOneMessage(mswk25075)
mswk25076 = "TALKFONT02/font00/I<565>"
funcOneMessage(mswk25076)
mswk25077 = "TALKFONT02/font00/I<566>"
funcOneMessage(mswk25077)
mswk25078 = "TALKFONT02/font00/I<567>"
funcOneMessage(mswk25078)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 7, "noturn")
-- A message without a speaker, with the item sound: the figurine is received.
funcOpenMessage("mess")
be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
mswk25090 = "TALKFONT01/font00/I<568>"
funcOneMessage(mswk25090)
funcCloseMessage("mess", "n_digilfm", "デジルフ", 7)
-- Brings the players' displays back, which were hidden for the talk.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
