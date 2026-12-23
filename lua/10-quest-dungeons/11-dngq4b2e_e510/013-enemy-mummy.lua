-- cal_e_pharaoh.lua
-- Called by Pharaohmon's sequences, each with its own word, to run its fight together with the Mummymon. It brings
-- them in one at a time, up to 12 alive, with other values on each difficulty, and picks its next move: summoning,
-- casting magic along with a Mummymon, or waiting.

-- g_magic is 1 while a Mummymon has its turn to cast; mag_e_mummy.lua sees to whose turn it is.
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 once Pharaohmon has answered that magic, so that it does so only once each time.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11 are one switch for each Mummymon. They only get a first value here; mag_e_mummy.lua uses them.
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
-- 'stset', from the entrance SQ_ENTR: makes Pharaohmon ready to answer magic again.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- 'check', from SQ_ITEM: counts the living Mummymon. SQ_ITEM1 follows if there is room for another, SQ_ITEM3 if all
-- 12 are there.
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
-- 'gen', from SQ_ITEM2: brings in one Mummymon, the first copy that is not alive, at Pharaohmon's own place and
-- direction.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            if be:SYSgetDifficulty() == 0 then
                -- The new Mummymon starts with its sequence SQ_NENTR. The two numbers after it differ by difficulty:
                -- its row in the table of enemies, then the HP it starts with.
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<116>/I<149>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 1 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<120>/I<896>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 2 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<124>/I<2738>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            end
            break
        end
    end
-- 'mck', from SQ_WAIT: chooses the next move by the number of living Mummymon and by whether one of them is casting.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            -- local_1 becomes 1 when a Mummymon has its turn to cast and Pharaohmon has not answered yet.
            if g_magic == 1 and g_switch == 0 then
                local_1 = 1
            end
        end
    end
    -- With room for more: SQ_ITEM6 if there is magic to answer, else SQ_ITEM5. How the two differ to the eye is not
    -- known.
    if count ~= 12 and local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM6", 0)
    elseif count ~= 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM5", 0)
    -- With all 12 alive it casts along by SQ_MAGC, or just stands.
    elseif local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
    else
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_WAIT", 0)
    end
-- 'magic', also from SQ_WAIT: only asks whether a Mummymon is casting, and if so casts along at once.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- 'reset', from SQ_MAGC1: the shared magic is over, so a Mummymon may ask for its turn again.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
