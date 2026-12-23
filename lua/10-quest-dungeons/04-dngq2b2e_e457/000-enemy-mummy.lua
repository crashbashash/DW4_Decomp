-- cal_e_pharaoh.lua
-- Called by Pharaohmon's own sequences to run its fight together with the Mummymon: it brings them in one at a time,
-- up to 12 alive and with higher values on harder difficulties, and picks its next move, such as summoning, magic or
-- waiting. The word the sequence calls with decides which part runs. It also frees the Mummymon's shared turn to cast
-- (g_magic) once Pharaohmon has answered a cast.

-- g_magic is 1 while a Mummymon's magic is under way. mag_e_mummy.lua sets it when a Mummymon's magic sequence asks
-- for a cast; the part 'reset' below puts it back to 0.
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 once Pharaohmon has answered that magic with a move of its own, so that it does so only once.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11: one switch for each of the twelve Mummymon. Not used further down: mag_e_mummy.lua sets them when
-- a cast is granted, hit_e_mummy.lua reads them.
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
-- stset: called from Pharaohmon's entrance (SQ_ENTR); clears a g_switch left at 1.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- check: called from SQ_ITEM. Counts the living Mummymon: SQ_ITEM1 if there is room for another, SQ_ITEM3 if all 12
-- are there. What the two look like is not known.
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
-- gen: called from SQ_ITEM2. Puts one Mummymon into the first free place, where Pharaohmon stands and facing the same
-- way.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            if be:SYSgetDifficulty() == 0 then
                -- SQ_NENTR is the sequence it enters with. The two whole numbers are its row in the table of enemies
                -- and the HP it starts with; both rise with the difficulty (normal, hard, very hard).
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<116>/I<149>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 1 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<120>/I<896>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 2 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<124>/I<2738>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            end
            break
        end
    end
-- mck: called while it waits (SQ_WAIT). Chooses the next move by the number of Mummymon and by whether one has magic
-- under way.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            -- local_1 becomes 1 when a Mummymon's magic is under way and Pharaohmon has not answered it yet.
            if g_magic == 1 and g_switch == 0 then
                local_1 = 1
            end
        end
    end
    -- Room for more and magic to answer: SQ_ITEM6. Room only: SQ_ITEM5. How the two differ on the screen is not
    -- known.
    if count ~= 12 and local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM6", 0)
    elseif count ~= 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM5", 0)
    -- All 12 are there: join in with magic if there is some to answer, otherwise go on waiting.
    elseif local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
    else
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_WAIT", 0)
    end
-- magic: also called from SQ_WAIT, but looks only for magic to answer and never summons.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- reset: called from SQ_MAGC1, Pharaohmon's magic. With g_magic back at 0, mag_e_mummy.lua can grant a Mummymon the
-- next cast.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
