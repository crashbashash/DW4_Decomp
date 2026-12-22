-- quest02.lua
-- Starts the quest Undead Yard: sets flags 409 (quest act in progress) and 377 (quest under way: Undead Yard), resets
-- the other quests' flags and turns the lobby's gate off. The quest giver then talks, with one page depending on the
-- difficulty.
mswk25061 = "TALKFONT02/font00/I<262>"
mswk25062 = "TALKFONT02/font00/I<263>"
mswk25063 = "TALKFONT02/font00/I<264>"
mswk25398 = "TALKFONT02/font00/I<265>"
mswk25399 = "TALKFONT02/font00/I<266>"
be:FLGset(409, 1)
be:FLGset(377, 1)
be:FLGset(571, 1)
be:FLGset(71, 0)
be:FLGset(72, 0)
be:FLGset(424, 1)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
be:DMsetSD("MODELCTRL", "g_cyexit", 0, "SQ_POWEROF")
be:SYSsetGateStage("GateOff", -1)
be:COUNTERset(2, 0)
be:FLGset(571, 0)
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
be:FLGset(376, 0)
be:FLGset(378, 0)
be:FLGset(379, 0)
be:FLGset(380, 0)
be:FLGset(381, 0)
be:FLGset(384, 0)
be:FLGset(386, 0)
be:FLGset(387, 0)
be:FLGset(388, 0)
be:FLGset(389, 0)
be:SYSctlFlagFolder("CLR", 11)
if be:SYSgetDifficulty() == 0 then
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2, "noturn")
    funcOpenMessage("talk", "n_digilfm", "デジルフ", 2)
    funcOneMessage(mswk25061)
    funcOneMessage(mswk25062)
    funcOneMessage(mswk25063)
    funcCloseMessage("talk", "n_digilfm", "デジルフ", 2)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMrun()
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
