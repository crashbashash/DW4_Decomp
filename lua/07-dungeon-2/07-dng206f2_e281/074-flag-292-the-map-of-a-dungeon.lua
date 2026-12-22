-- hit_n_recorderdng.lua
-- When a player hits the dungeon's recorder, freezes enemies and players, shows the map of this area with a cursor
-- for each player, and displays a message. Sets flag 292, which the stage's start script checks when it looks whether
-- the map is there.
g_npcRamNo = be:MDLgetRamNo()
g_messPlayerNo = be:BLTgetShootRamNo()
if be:DMgetCount() == 0 then
    be:MDLsetDMGTurn(0)
    be:MDLsetSeq("SQ_TALK")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:sd("GENERATER", nil, -1, "ONFREEZE")
    local playerName = be:SYSgetPlayerName(g_messPlayerNo)
    be:sd("MODELCTRL", playerName, g_messPlayerNo, "SQ_WAIT", 0)
    be:DMchkSD("PLAYER", playerName, g_messPlayerNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    mswk65013 = "TALKFONT01/font00/I<9>"
    be:FLGset(292, 1)
    if be:MDLisLive("j_map206f2", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map206f2", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
    funcOpenMessage("mess", "n_recorderdng")
    funcOneMessage(mswk65013)
    funcCloseMessage("mess", "n_recorderdng")
    be:DMchkSD("MODELCTRL", "n_recorderdng", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:DMsetSD("GENERATER", nil, -1, "OFFREEZE")
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
