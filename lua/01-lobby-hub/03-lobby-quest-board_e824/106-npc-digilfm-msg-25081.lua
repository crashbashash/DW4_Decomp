-- quest06.lua
-- Starts the quest Dungeon of Doom from the talk with the lobby's n_digilfm: sets flag 381 (quest under way: Dungeon
-- of Doom) and flag 409 (quest act in progress), and clears the flags of the other quests.
be:FLGset(409, 1)
be:FLGset(381, 1)
be:FLGset(71, 0)
be:FLGset(72, 0)
be:FLGset(424, 1)
be:SYSsetGateStage("GateOff", -1)
be:COUNTERset(2, 0)
be:FLGset(571, 0)
be:FLGset(572, 0)
be:FLGset(573, 0)
be:FLGset(574, 0)
be:FLGset(575, 0)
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
be:SYSctlFlagFolder("CLR", 11)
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
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMrun()
