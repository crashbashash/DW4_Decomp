-- hit_n_agumon.lua
-- Talk with Agumon when a player hits him: stops the quest's clock, the enemies and their generators, shows two pages
-- of text and then lets everything go on. Does nothing while a scene is playing.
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
    funcOpenMessage("talk", "n_agumon", "アグモン")
    funcOneMessage(mswk61009)
    funcOneMessage(mswk61010)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMchkSD("MODELCTRL", "n_agumon", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:DMsetSD("GENERATER", nil, -1, "OFFREEZE")
    be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_RESTART")
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
