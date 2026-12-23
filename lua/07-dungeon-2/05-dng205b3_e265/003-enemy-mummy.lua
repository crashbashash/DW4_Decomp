-- cal_e_pharaoh.lua
-- Called by Pharaohmon's sequences to run his fight with the Mummymon. The word a sequence calls with decides what is
-- done: bring in one Mummymon where he stands (at most 12 alive), choose his next move, or begin and end his answer
-- to a Mummymon's magic. That answer is his own magic, SQ_MAGC; the scripts have a healing hit for the Mummymon that
-- counts only during it.

-- g_magic: 1 once a wounded Mummymon's request for magic was granted (see mag_e_mummy.lua). Only reset below ends it,
-- so until then no other request is granted.
if not g_magic then
    g_magic = 0
end
-- g_switch: 1 once Pharaohmon has answered that magic with his own, so that he does so only once. hit_e_mummy.lua
-- lets its healing hit work only while it is 1.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11 are the Mummymon's own switches, one each: whose request was granted, and whether he was hit since.
-- Here they are only created.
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
-- stset comes from his entrance (SQ_ENTR): g_switch is cleared for the new fight.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- check comes from SQ_ITEM: is there room for another Mummymon?
elseif be:MDLisCallName("check") == 1 then
    local count = 0
    local local_1
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
        end
    end
    -- Fewer than 12 alive: SQ_ITEM1. With all 12 there: SQ_ITEM3. What the two look like is not known; the Mummymon
    -- itself is brought in by SQ_ITEM2, through gen.
    if count ~= 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM1", 0)
    elseif count == 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM3", 0)
    end
-- gen comes from SQ_ITEM2: brings in one Mummymon, under the first free number, at his own place and direction.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            -- Normal, hard, very hard. SQ_NENTR is the Mummymon's first sequence. The two numbers are the row in the
            -- table of enemies and the HP it starts with; both rise with the difficulty.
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
-- mck comes from SQ_WAIT: chooses the next move by the number of Mummymon and whether there is magic of theirs to
-- answer.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            -- local_1 is 1 when a Mummymon is alive, magic is under way and he has not answered it yet.
            if g_magic == 1 and g_switch == 0 then
                local_1 = 1
            end
        end
    end
    -- Room for more and magic to answer: SQ_ITEM6. Room only: SQ_ITEM5. Only the first counts as his answer; how the
    -- two look, and how they differ from SQ_ITEM, is not known.
    if count ~= 12 and local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM6", 0)
    elseif count ~= 12 then
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_ITEM5", 0)
    -- All 12 are there: he casts if there is magic to answer, else he goes on waiting.
    elseif local_1 == 1 then
        g_switch = 1
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
    else
        be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_WAIT", 0)
    end
-- magic also comes from SQ_WAIT: he only answers the Mummymon's magic, without calling new ones.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- reset comes from SQ_MAGC1: his answer is over. The healing hit no longer counts (g_switch 0), and the next
-- Mummymon's request can be granted (g_magic 0).
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
