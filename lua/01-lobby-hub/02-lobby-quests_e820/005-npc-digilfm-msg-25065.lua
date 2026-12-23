-- quest03.lua
-- Starts the quest Forbidden Shrine, when the player accepts it in the talk with the quest giver (bML01019,
-- bML01020): sets flags 409 (quest act in progress) and 378 (quest under way: Forbidden Shrine), drops every other
-- quest and closes the return gate and the exit to stagML02. The quest giver explains the task and hands over the
-- figurine that is to be placed in the shrine.

-- 409: a quest is in progress. While it is on, start.lua keeps the return gate g_cyexit without power.
be:FLGset(409, 1)
be:FLGset(378, 1)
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
-- Gives the party key item 11, the offering: the figurine that is to silence the ghost in the shrine.
be:SYSctlFlagFolder("SET", 11)
-- Counter 2 holds the dungeon that flags 100 to 299 belong to; 0 forgets it.
be:COUNTERset(2, 0)
-- 572 to 575: progress in a chain of quests. No script of this stage asks for them.
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
-- 376, 377 and 379 to 381: the other quests are no longer under way, so only one can run at a time.
be:FLGset(376, 0)
be:FLGset(377, 0)
be:FLGset(379, 0)
be:FLGset(380, 0)
be:FLGset(381, 0)
-- 384, 385 and 387 to 389: the middle of the other quests. This quest's own flag, 386, is left alone; treasure03.lua
-- clears it with the reward.
be:FLGset(384, 0)
be:FLGset(385, 0)
be:FLGset(387, 0)
be:FLGset(388, 0)
be:FLGset(389, 0)
-- Closes the window of the choice before; then the quest giver explains the task, the ghost and the figurine.
funcCloseMessage("talk", "n_digilfm", "デジルフ", 3, "noturn")
funcOpenMessage("talk", "n_digilfm", "デジルフ", 3)
mswk25065 = "TALKFONT02/font00/I<268>"
funcOneMessage(mswk25065)
mswk25066 = "TALKFONT02/font00/I<269>"
funcOneMessage(mswk25066)
mswk25067 = "TALKFONT02/font00/I<270>"
funcOneMessage(mswk25067)
mswk25089 = "TALKFONT02/font00/I<271>"
funcOneMessage(mswk25089)
mswk25068 = "TALKFONT02/font00/I<272>"
funcOneMessage(mswk25068)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 3, "demo")
-- A message without a speaker, with the item sound: the players have received the figurine.
funcOpenMessage("mess")
be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
mswk25080 = "TALKFONT01/font00/I<273>"
funcOneMessage(mswk25080)
funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
-- The players' displays, hidden during the talk, come back.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
