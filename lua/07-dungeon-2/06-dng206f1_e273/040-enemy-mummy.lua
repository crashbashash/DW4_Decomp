-- cal_e_pharaoh.lua
-- Called by Pharaohmon's sequences to run its fight with the Mummymon: it brings them in one at a time, up to 12
-- alive, with other values for each difficulty, and picks its next move, such as summoning, magic or waiting. It
-- casts only while a mummy is alive and g_magic is 1; what sets that in this stage is not known.

-- g_magic belongs to the mummies' taking turns at magic (mag_e_mummy.lua, not among this stage's scripts); 1 lets
-- Pharaohmon cast. What sets it to 1 in this stage is not known.
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 while Pharaohmon is busy with its own magic, so that it does not begin twice.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11, one for each mummy, only get a first value here; nothing below uses them. They too belong to
-- mag_e_mummy.lua, which keeps whose turn it is.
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
-- Called when Pharaohmon appears (SQ_ENTR): it is not casting.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- Called from SQ_ITEM, before a summoning: with fewer than 12 mummies alive it goes on to SQ_ITEM1, otherwise to
-- SQ_ITEM3.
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
-- Called from SQ_ITEM2: puts one mummy, the first number that is free, at Pharaohmon's own place and direction.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            -- Normal, hard and very hard differ in the two numbers handed over: the mummy's row in the table of
            -- enemies, then the HP it starts with.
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
-- Called from SQ_WAIT: chooses the next move by whether there is room for a mummy and whether magic is due.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            if g_magic == 1 and g_switch == 0 then
                -- Magic is due: a mummy is alive, g_magic is 1 and Pharaohmon is not casting yet.
                local_1 = 1
            end
        end
    end
    -- SQ_ITEM6: room and magic due. SQ_ITEM5: only room. SQ_MAGC: only magic. Otherwise it stands. How ITEM5 and
    -- ITEM6 differ to the eye is not known.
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
-- Also called from SQ_WAIT: looks only at the magic, not at the summoning. Why SQ_WAIT has both this call and 'mck'
-- is not known.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- Called from SQ_MAGC1: the magic is done, and both variables are free for the next one.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
