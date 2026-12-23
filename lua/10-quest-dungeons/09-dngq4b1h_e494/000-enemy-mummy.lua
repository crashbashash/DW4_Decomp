-- cal_e_pharaoh.lua
-- Called by Pharaohmon's sequences to run its fight with the Mummymon: it brings them in one at a time, up to 12
-- alive and with higher values on higher difficulties, and picks its next move: summoning, answering a Mummymon's
-- request for magic, or waiting. The word the sequence calls with (stset, check, gen, mck, magic, reset) says which
-- part runs.

-- 1 while a Mummymon's request for magic is open; mag_e_mummy.lua sets it, 'reset' below clears it.
if not g_magic then
    g_magic = 0
end
-- 1 once Pharaohmon has begun to answer that request, so that it does not answer twice.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11: one switch per Mummymon, set in mag_e_mummy.lua. Here they are only created, never asked for.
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
-- Called while Pharaohmon enters (SQ_ENTR): no request is being answered yet.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- Called from SQ_ITEM: is there room for another Mummymon? SQ_ITEM1 if fewer than 12 are alive, SQ_ITEM3 if all 12
-- are.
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
-- Called from SQ_ITEM2: the first free copy of the 12 appears at Pharaohmon's own place, facing the same way.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            if be:SYSgetDifficulty() == 0 then
                -- SQ_NENTR is the sequence it enters with. The two I<> numbers are its row in the table of enemies
                -- and the HP it starts with; both rise with the difficulty.
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<116>/I<149>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 1 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<120>/I<896>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 2 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<124>/I<2738>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            end
            break
        end
    end
-- Called from SQ_WAIT: chooses the next move by the number of living Mummymon and by whether a request for magic is
-- open.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            if g_magic == 1 and g_switch == 0 then
                local_1 = 1
            end
        end
    end
    -- Room for more and a request open: SQ_ITEM6. Room only: SQ_ITEM5. Request only: the magic, SQ_MAGC. Neither: go
    -- on waiting.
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
-- Also called from SQ_WAIT: goes straight to the magic if a request is open and at least one Mummymon is alive.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- Called from SQ_MAGC1, during the magic: the request is dealt with, and the next Mummymon may ask.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
