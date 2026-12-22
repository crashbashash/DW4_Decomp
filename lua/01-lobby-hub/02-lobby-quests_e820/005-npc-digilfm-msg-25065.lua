-- quest03.lua
-- Starts the quest Forbidden Shrine: sets flags 409 (quest act in progress) and 378 (quest under way: Forbidden
-- Shrine), resets the other quests' flags and turns the gate off. After the quest giver's talk, a message with the
-- item sound follows.
be:FLGset(409, 1)
be:FLGset(378, 1)
be:FLGset(571, 1)
be:FLGset(71, 0)
be:FLGset(72, 0)
be:FLGset(424, 1)
be:DMsetSD("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
be:DMsetSD("MODELCTRL", "g_cyexit", 0, "SQ_POWEROF")
be:SYSsetGateStage("GateOff", -1)
be:SYSctlFlagFolder("SET", 11)
be:COUNTERset(2, 0)
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
be:FLGset(376, 0)
be:FLGset(377, 0)
be:FLGset(379, 0)
be:FLGset(380, 0)
be:FLGset(381, 0)
be:FLGset(384, 0)
be:FLGset(385, 0)
be:FLGset(387, 0)
be:FLGset(388, 0)
be:FLGset(389, 0)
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
funcOpenMessage("mess")
be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
mswk25080 = "TALKFONT01/font00/I<273>"
funcOneMessage(mswk25080)
funcCloseMessage("mess", "n_digilfm", "デジルフ", 3)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
