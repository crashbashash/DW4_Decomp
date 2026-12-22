-- hit_n_girumon.lua
-- Talk with Guilmon (n_girumon), run when a player hits him: stops the stage timer, freezes enemies and their
-- generators, shows one page of text, then lets them go on. The timer restarts only while flag 144 is off, that is,
-- until enough enemies are defeated.
if be:DMgetCount() == 0 then
    be:MDLsetSeq("SQ_TALK")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:sd("GENERATER", nil, -1, "ONFREEZE")
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
    g_npcRamNo = be:MDLgetRamNo()
    g_messPlayerNo = be:BLTgetShootRamNo()
    local playerName = be:SYSgetPlayerName(g_messPlayerNo)
    be:sd("MODELCTRL", playerName, g_messPlayerNo, "SQ_WAIT", 0)
    be:DMchkSD("PLAYER", playerName, g_messPlayerNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    funcOpenMessage("talk", "n_girumon", "ギルモン")
    funcOneMessage(mswk61011)
    funcCloseMessage("talk", "n_girumon", "ギルモン")
    be:DMchkSD("MODELCTRL", "n_girumon", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    if be:FLGisOn(144) ~= 1 then
        be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_RESTART")
    end
    be:DMsetSD("GENERATER", nil, -1, "OFFREEZE")
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
