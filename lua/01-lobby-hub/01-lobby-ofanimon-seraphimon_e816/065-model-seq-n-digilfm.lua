-- hit_n_digilfm.lua
-- Runs when a player hits, that is talks to, one of the lobby's Digi-Elves (n_digilfm): hides the displays, stops
-- everybody and starts the talk script of that copy, then turns the Digi-Elf back, except copy 0.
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
    if be:MDLgetRamNo() ~= 0 then
        be:DMsetSD("MODELCTRL", "n_digilfm", g_npcRamNo, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. rotStr, 10)
    end
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
