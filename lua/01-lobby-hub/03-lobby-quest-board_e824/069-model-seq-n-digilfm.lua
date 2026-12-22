-- hit_n_digilfm.lua
-- Runs when an n_digilfm person in the lobby is hit, which is how one talks to them: stops players and enemies,
-- starts the talk script of that copy and then restores the old direction. Nothing starts while a scene is playing.
if be:DMgetCount() == 0 then
    local rotStr = be:MDLgetRotStr(0, 0, 0)
    be:MDLsetSeq("SQ_TALK")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    g_npcRamNo = be:MDLgetRamNo()
    g_messPlayerNo = be:BLTgetShootRamNo()
    if be:MDLgetRamNo() < 10 then
        be:DMsetLua("n_digilfm_0" .. be:MDLgetRamNo() .. ".lua")
    else
        be:DMsetLua("n_digilfm_" .. be:MDLgetRamNo() .. ".lua")
    end
    be:DMchkSD("MODELCTRL", "n_digilfm", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 15)
    be:DMsetSD("MODELCTRL", "n_digilfm", g_npcRamNo, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. rotStr, 10)
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
