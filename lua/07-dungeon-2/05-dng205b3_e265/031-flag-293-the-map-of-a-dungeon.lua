-- hit_n_recorderdng.lua
-- When a player hits (talks to) the dungeon's recorder, the enemies freeze, a message is shown, and the stage map
-- with a cursor for each player appears if it is not there yet. Sets flag 293, by which the stage start knows that
-- the map was obtained.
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
    mswk65011 = "TALKFONT01/font00/I<9>"
    be:FLGset(293, 1)
    if be:MDLisLive("j_map205b3", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map205b3", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
    funcOpenMessage("mess", "n_recorderdng")
    funcOneMessage(mswk65011)
    funcCloseMessage("mess", "n_recorderdng")
    be:DMchkSD("MODELCTRL", "n_recorderdng", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:DMsetSD("GENERATER", nil, -1, "OFFREEZE")
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
