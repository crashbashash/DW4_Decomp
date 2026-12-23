-- matg02.lua
-- When a player enters or leaves the area and somebody is in it, takes enemy group 4 away; its enemies count as still
-- to come. Starts group 2 only while flag 121 is on (the way back against the clock) and flag 101 (group 2 finished)
-- is off. Finishing group 2 opens door 0. No script of this stage sets flag 121, and where door 0 leads is not known.
if be:MATisPlayer() == 1 then
    -- Group 4 has its own area, which in turn takes group 2 away and starts group 4 again unless it is finished (flag
    -- 103). The reason is not stated.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    -- Flag 121 is only read in this stage; which script sets it is not known from here. Flag 101 is set by gene02.lua
    -- when group 2 is finished.
    if be:FLGisOn(121) == 1 and be:FLGisOn(101) ~= 1 then
        -- The last value, 1, is the delay: the group starts one frame later.
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
end
