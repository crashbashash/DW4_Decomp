-- quest04.lua
-- Starts the quest Captive Dungeon, when the player accepts it in the talk with the quest giver (bML01022, bML01023):
-- sets flags 409 (quest act in progress) and 379 (quest under way: Captive Dungeon), drops every other quest and
-- closes the return gate and the exit to stagML02. The quest giver then warns about the rules of the dungeon.

-- 409: a quest is in progress. While it is on, start.lua keeps the return gate g_cyexit without power.
be:FLGset(409, 1)
be:FLGset(379, 1)
-- While flag 571 (quest act in progress) is on, the first Digi-Elf (n_digilff 0), the Call Keeper, does not offer to
-- call friends.
be:FLGset(571, 1)
-- 71 and 72 are states of a city gate or lever; no script of this stage asks for them.
be:FLGset(71, 0)
be:FLGset(72, 0)
-- 424 closes the exit to stage stagML02 (mate01.lua) for as long as the quest lasts; g_cytrerp2 loses its power with
-- the same flag.
be:FLGset(424, 1)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
-- g_cyexit is the return gate, which leads back to the stage last left by Gate Disk. That stage is forgotten here, so
-- the gate goes dark.
be:DMsetSD("MODELCTRL", "g_cyexit", 0, "SQ_POWEROF")
be:SYSsetGateStage("GateOff", -1)
-- Counter 2 holds the dungeon that flags 100 to 299 belong to; 0 forgets it.
be:COUNTERset(2, 0)
-- 572 to 575: progress in a chain of quests. No script of this stage asks for them.
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
-- 376 to 378, 380 and 381: the other quests are no longer under way, so only one can run at a time.
be:FLGset(376, 0)
be:FLGset(377, 0)
be:FLGset(378, 0)
be:FLGset(380, 0)
be:FLGset(381, 0)
-- 384 to 386, 388 and 389: the middle of the other quests. This quest's own flag, 387, is left alone; treasure04.lua
-- clears it with the reward.
be:FLGset(384, 0)
be:FLGset(385, 0)
be:FLGset(386, 0)
be:FLGset(388, 0)
be:FLGset(389, 0)
-- Key item 11 is the offering, the figurine for the quest Forbidden Shrine. It is taken away because that quest is
-- dropped.
be:SYSctlFlagFolder("CLR", 11)
-- Closes the window of the choice before. The talk then warns that one leaves only by beating the boss and cannot
-- recover HP inside.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 4, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 4)
mswk25070 = "TALKFONT02/font00/I<274>"
funcOneMessage(mswk25070)
mswk25071 = "TALKFONT02/font00/I<275>"
funcOneMessage(mswk25071)
mswk25072 = "TALKFONT02/font00/I<276>"
funcOneMessage(mswk25072)
mswk25073 = "TALKFONT02/font00/I<277>"
funcOneMessage(mswk25073)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 4)
-- The players' displays, hidden during the talk, come back.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
