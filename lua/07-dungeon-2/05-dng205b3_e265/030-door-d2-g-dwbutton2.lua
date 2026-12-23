-- hit_g_dwbutton2.lua
-- When a player hits one of the two linked wall buttons, it switches on and sets flag 208 or 209. If the other is on
-- too, door 7 opens and both stay lit; otherwise the button is told to switch off again after 15 frames, or 270 when
-- somebody plays alone. off_g_dwbutton2.lua then clears its flag.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
local local_2 = 0
-- Frames until the button goes off: 270 (4.5 seconds) leave one player alone time to reach the other button; with 15
-- (a quarter second) several players must hit both almost together.
if be:SYSgetPlayerNinzu() == 1 then
    local_2 = 270
else
    local_2 = 15
end
-- Button 0, flag 208: it is on. A button that is already on does not react.
if be:MDLgetRamNo() == 0 then
    if be:FLGisOn(208) == 0 then
        -- The player who hit it breaks off his blow and stands.
        be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
        be:MDLsetSeq("SQ_SWON")
        be:FLGset(208, 1)
        -- Flag 209: the other button is still on. Door 7 opens and its invisible wall goes. With both flags on,
        -- start.lua has the door open at the next visit.
        if be:FLGisOn(209) == 1 then
            be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
            -- The other button is told to stay lit. The one just hit is playing SQ_SWON and simply gets no order to
            -- go off.
            be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_ONLOOP")
        else
            -- The other is off: this one goes off after the delay, and off_g_dwbutton2.lua clears flag 208. start.lua
            -- also clears both flags unless both are on.
            be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF", local_2)
        end
    end
-- Button 1, flag 209: the same the other way round.
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(209) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(209, 1)
    if be:FLGisOn(208) == 1 then
        be:sd("MODELCTRL", "g_d2door", 7, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_SWOF", local_2)
    end
end
