-- cal_e_pharaoh.lua
-- Runs the fight of the enemy Pharaohmon with his Mummymon. His sequences call it with a word: it brings in one
-- Mummymon at a time, up to 12 alive, lets him answer a Mummymon's request for magic with his own SQ_MAGC, and picks
-- his next move while he waits. What the moves SQ_ITEM1, 3, 5 and 6 look like and what the magic does is not shown
-- here.

-- g_magic: 1 while the magic request of a Mummymon is granted; mag_e_mummy.lua lets only one at a time have it.
if not g_magic then
    g_magic = 0
end
-- g_switch: 1 once Pharaohmon has taken up that request, so that he does not answer it twice. Any call of
-- mag_e_mummy.lua puts it back to 0.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11: one switch for each Mummymon, telling whose request it is. They are only created here;
-- mag_e_mummy.lua sets and clears them.
if not g_sw0 then
    g_sw0 = 0
end
if not g_sw1 then
    g_sw1 = 0
end
if not g_sw2 then
    g_sw2 = 0
end
if not g_sw3 then
    g_sw3 = 0
end
if not g_sw4 then
    g_sw4 = 0
end
if not g_sw5 then
    g_sw5 = 0
end
if not g_sw6 then
    g_sw6 = 0
end
if not g_sw7 then
    g_sw7 = 0
end
if not g_sw8 then
    g_sw8 = 0
end
if not g_sw9 then
    g_sw9 = 0
end
if not g_sw10 then
    g_sw10 = 0
end
if not g_sw11 then
    g_sw11 = 0
end
-- Called from his entrance SQ_ENTR: no request is taken up yet.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- Called from SQ_ITEM: goes on with SQ_ITEM1 while there is room for another Mummymon, with SQ_ITEM3 when all 12 are
-- alive.
elseif be:MDLisCallName("check") == 1 then
    local count = 0
    local local_1
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
        end
    end
    if count ~= 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM1", 0)
    elseif count == 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM3", 0)
    end
-- Called from SQ_ITEM2: puts the first missing Mummymon where Pharaohmon stands, facing the same way.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            -- Difficulty: 0 normal, 1 hard, 2 very hard. The two numbers after SQ_NENTR rise with it: the row in the
            -- table of enemies, then the HP the Mummymon starts with.
            if be:SYSgetDifficulty() == 0 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<116>/I<149>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 1 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<120>/I<896>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 2 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<124>/I<2738>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            end
            break
        end
    end
-- Called from SQ_WAIT: chooses the next move by whether there is room for a Mummymon and whether a request for magic
-- is open.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            -- A request is granted and Pharaohmon has not answered it yet.
            if g_magic == 1 and g_switch == 0 then
                local_1 = 1
            end
        end
    end
    -- Room and a request: SQ_ITEM6. Only room: SQ_ITEM5. Only a request: the magic SQ_MAGC. Neither: he keeps
    -- waiting. How SQ_ITEM5 and 6 differ to the eye is not known.
    if count ~= 12 and local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM6", 0)
    elseif count ~= 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM5", 0)
    elseif local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
    else
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_WAIT", 0)
    end
-- Also called from SQ_WAIT: only looks for an open request and answers it with SQ_MAGC, never summons. Why SQ_WAIT
-- makes both checks is not known.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- Called from SQ_MAGC1: the request is dealt with, so the next Mummymon may ask.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
