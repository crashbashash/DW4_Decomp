-- quest02.lua
-- Starts the quest Undead Yard, when the player accepts it in the talk with the quest giver (bML01016, bML01017):
-- sets flags 409 (quest act in progress) and 377 (quest under way: Undead Yard), drops every other quest and closes
-- the return gate and the exit to stagML02. The quest giver then explains the task; the time limit he names depends
-- on the difficulty.
mswk25061 = "TALKFONT02/font00/I<262>"
mswk25062 = "TALKFONT02/font00/I<263>"
mswk25063 = "TALKFONT02/font00/I<264>"
mswk25398 = "TALKFONT02/font00/I<265>"
mswk25399 = "TALKFONT02/font00/I<266>"
-- 409: a quest is in progress. While it is on, start.lua keeps the return gate g_cyexit without power.
be:FLGset(409, 1)
be:FLGset(377, 1)
-- 571 makes the first Digi-Elf (n_digilff 0) stop offering to call friends. It is cleared again below, so during this
-- quest she still offers it.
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
be:FLGset(571, 0)
-- 572 to 575: progress in a chain of quests. No script of this stage asks for them.
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
-- 376 and 378 to 381: the other quests are no longer under way, so only one can run at a time.
be:FLGset(376, 0)
be:FLGset(378, 0)
be:FLGset(379, 0)
be:FLGset(380, 0)
be:FLGset(381, 0)
-- 384 and 386 to 389: the middle of the other quests. This quest's own flag, 385, is left alone; treasure02.lua
-- clears it with the reward.
be:FLGset(384, 0)
be:FLGset(386, 0)
be:FLGset(387, 0)
be:FLGset(388, 0)
be:FLGset(389, 0)
-- Key item 11 is the offering, the figurine for the quest Forbidden Shrine. It is taken away because that quest is
-- dropped.
be:SYSctlFlagFolder("CLR", 11)
-- Normal: the quest giver allows 30 minutes. The branches differ only in this page.
if be:SYSgetDifficulty() == 0 then
    -- Closes the window of the choice before; a new one opens for the explanation.
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2, "noturn")
    funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
    funcOneMessage(mswk25061)
    funcOneMessage(mswk25062)
    funcOneMessage(mswk25063)
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
    -- The players' displays, hidden during the talk, come back.
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMrun()
-- Hard: 40 minutes.
elseif be:SYSgetDifficulty() == 1 then
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2, "noturn")
    funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
    funcOneMessage(mswk25061)
    funcOneMessage(mswk25398)
    funcOneMessage(mswk25063)
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMrun()
-- Very hard: 50 minutes.
elseif be:SYSgetDifficulty() == 2 then
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2, "noturn")
    funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
    funcOneMessage(mswk25061)
    funcOneMessage(mswk25399)
    funcOneMessage(mswk25063)
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMrun()
end
