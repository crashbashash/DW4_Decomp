-- matg11.lua
-- If all players are in the area, flag 121 is on (set outside this stage; the exit then ends the visit with the
-- closing scene) and flag 110 (group 11 finished) is off, shuts door 7 and starts enemy group 11. The door opens
-- again when the group is finished. The area works only once per stay, even if the conditions were not met.
if be:FLGisOn(121) == 1 and be:MATisAllPlayer() == 1 and be:FLGisOn(110) ~= 1 then
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall08", 0, "ONHIT")
    -- Flag 138 stands for door 0 having been shut: with it on, the area of group 1 does not shut that door. Why it is
    -- set here is not known.
    be:FLGset(138, 1)
    be:sd("GENERATER", nil, -1, "START", "GENE-11")
end
-- Outside the condition: after its first run the area is dead for this stay, whether the fight has started or not.
be:MATsetRun(0)
