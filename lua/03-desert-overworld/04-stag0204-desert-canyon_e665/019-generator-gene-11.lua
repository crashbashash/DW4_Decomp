-- matf00.lua
-- Runs when a player enters or leaves the area at the scorpion gates. Before flag 49 is set, gate 0 shuts once
-- everybody is inside, once per visit. With flag 49 on, a player here powers up cannons 0 to 3, and with the whole
-- party here enemy group 11 starts; finishing it opens both gates. No script of this stage sets flag 49.
if be:MATisPlayer() == 1 and be:FLGisOn(49) == 1 then
    -- start.lua places these four cannons only when flag 49 is on.
    be:sd("MODELCTRL", "g_cannon01", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 2, "SQ_POWERON")
    be:sd("MODELCTRL", "g_cannon01", 3, "SQ_POWERON")
end
if be:MATisAllPlayer() == 1 then
    -- Flag 50: group 11 is beaten and the gates are open (set by gene11.lua). g_IFLG00: the gate has already shut in
    -- this visit.
    if be:FLGisOn(49) == 0 and be:FLGisOn(50) == 0 and g_IFLG00 ~= 1 then
        g_IFLG00 = 1
        -- Only gate 0 is shut here; nothing in this script touches gate 1. The invisible wall makes the closed gate
        -- solid.
        be:sd("MODELCTRL", "g_scorpiongatez02", 0, "SQ_SWOF")
        be:sd("HITLANDMODEL", "hitscorpiongatez020", 0, "ONHIT")
    elseif be:FLGisOn(49) == 1 then
        -- When this group is finished, gene11.lua opens both scorpion gates and sets flag 50. A group already
        -- finished does not start again.
        be:sd("GENERATER", nil, -1, "START", "GENE-11")
    end
end
