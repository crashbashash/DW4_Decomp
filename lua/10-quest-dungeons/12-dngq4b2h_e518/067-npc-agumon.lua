-- hit_n_agumon.lua
-- Runs when a player hits, that is talks to, Agumon: hides the players' displays, holds players and enemies still,
-- and plays a talk of two pages. If a scene is already playing, no talk starts.
if be:DMgetCount() == 0 then
    be:MDLsetSeq("SQ_TALK")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:sd("GENERATER", nil, -1, "ONFREEZE")
    g_npcRamNo = be:MDLgetRamNo()
    g_messPlayerNo = be:BLTgetShootRamNo()
    local playerName = be:SYSgetPlayerName(g_messPlayerNo)
    be:sd("MODELCTRL", playerName, g_messPlayerNo, "SQ_WAIT", 0)
    be:DMchkSD("PLAYER", playerName, g_messPlayerNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    funcOpenMessage("talk", "n_agumon", "アグモン")
    funcOneMessage(mswk61074)
    funcOneMessage(mswk61075)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMchkSD("MODELCTRL", "n_agumon", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:DMsetSD("GENERATER", nil, -1, "OFFREEZE")
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
