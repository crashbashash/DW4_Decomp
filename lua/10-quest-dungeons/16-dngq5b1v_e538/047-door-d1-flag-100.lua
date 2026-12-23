-- hit_g_dbutton1.lua
-- Runs when a floor button (g_dbutton1) switches on, called by its sequence SQ_SWON. Buttons 0 and 1 open doors 2 and
-- 3 and uncover the area behind them; buttons 2 and 3 open doors 5 and 7 and shut doors 4 and 6. Flags 100, 101, 111
-- and 112 record this for buttons 0 to 3, and start.lua then sets the doors that way on the next visit.
local local_0
if be:MDLgetRamNo() == 0 then
    -- The door opens after half a second; its invisible wall goes a little later.
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    be:FLGset(100, 1)
    -- Both doors share one set of g_dcap objects, flat lids that hide an area. If flag 101 (door 3 open) is on, they
    -- are gone already.
    if be:FLGisOn(101) ~= 1 then
        for ramNo = 44, 73 do
            -- SQ_DDMG makes a lid break up and vanish.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 1 then
    be:sd("MODELCTRL", "g_d1door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
    be:FLGset(101, 1)
    -- The same lids: flag 100 means door 2 is open and they are already gone.
    if be:FLGisOn(100) ~= 1 then
        for ramNo = 44, 73 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Buttons 2 and 3 swap two doors: the one open so far shuts and becomes solid, the other opens.
elseif be:MDLgetRamNo() == 2 then
    be:sd("MODELCTRL", "g_d1door", 4, "SQ_SWOF", 15)
    be:sd("HITLANDMODEL", "doorwall05", 0, "ONHIT")
    be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
    be:FLGset(111, 1)
elseif be:MDLgetRamNo() == 3 then
    be:sd("MODELCTRL", "g_d1door", 6, "SQ_SWOF", 15)
    be:sd("HITLANDMODEL", "doorwall07", 0, "ONHIT")
    be:sd("MODELCTRL", "g_d1door", 7, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
    be:FLGset(112, 1)
end
