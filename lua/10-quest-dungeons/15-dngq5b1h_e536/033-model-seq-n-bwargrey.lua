-- hit_n_bwargrey.lua
-- Starts the talk when a player speaks to (hits) BlackWarGreymon: hides the players' displays, stops players and
-- enemies, and runs the talk for this copy of him and the difficulty. Afterwards he turns back to where he faced.
-- Does nothing during a scene.
local local_0
if be:DMgetCount() == 0 then
    local rotStr = be:MDLgetRotStr(0, 0, 0)
    be:MDLsetSeq("SQ_TALK")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    g_npcRamNo = be:MDLgetRamNo()
    g_messPlayerNo = be:BLTgetShootRamNo()
    local playerName = be:SYSgetPlayerName(g_messPlayerNo)
    be:sd("MODELCTRL", playerName, g_messPlayerNo, "SQ_WAIT", 0)
    be:DMchkSD("PLAYER", playerName, g_messPlayerNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    if be:SYSgetDifficulty() == 0 then
        local_0 = "n"
    elseif be:SYSgetDifficulty() == 1 then
        local_0 = "h"
    else
        local_0 = "v"
    end
    if be:MDLgetRamNo() < 10 then
        be:DMsetLua("n_bwargrey_0" .. be:MDLgetRamNo() .. local_0 .. ".lua")
    else
        be:DMsetLua("n_bwargrey_" .. be:MDLgetRamNo() .. local_0 .. ".lua")
    end
    be:DMchkSD("MODELCTRL", "n_bwargrey", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:DMsetSD("MODELCTRL", "n_bwargrey", g_npcRamNo, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. rotStr)
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
