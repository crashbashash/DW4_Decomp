-- matt01.lua
-- The trap for a wrong offering on the hard difficulty: while flag 143 (wrong item put on the pedestal, set by
-- putitemyes.lua) is on, a player who enters the area switches on eight damage floors and two arrow shooters. They go
-- off when nobody is left in it. On very hard, enemy group 14 is the trap instead.
local local_0
-- 0 is normal, 1 hard, 2 very hard.
if be:SYSgetDifficulty() == 1 then
    if be:MATisPlayer() == 1 then
        -- Only the end of enemy group 14 clears flag 143 in this stage, and that group belongs to very hard.
        if be:FLGisOn(143) == 1 then
            for ramNo = 0, 7 do
                -- From now on the standing sequence of the floor plays its part 'ON', the one that hurts.
                be:DMsetSD("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/ON")
            end
            be:DMsetSD("MODELCTRL", "g_darrowshotter", 0, "SQ_POWERON")
            be:DMsetSD("MODELCTRL", "g_darrowshotter", 1, "SQ_POWERON")
        end
    else
        -- Nobody is in the area any more: floors and shooters off. As above, these are scene steps, but no DMrun
        -- follows here; why is not known.
        for ramNo = 0, 7 do
            be:DMsetSD("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/OFF")
        end
        be:DMsetSD("MODELCTRL", "g_darrowshotter", 0, "SQ_POWEROF")
        be:DMsetSD("MODELCTRL", "g_darrowshotter", 1, "SQ_POWEROF")
    end
end
