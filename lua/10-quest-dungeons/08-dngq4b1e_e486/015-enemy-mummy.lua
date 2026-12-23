-- cal_e_pharaoh.lua
-- Called by Pharaohmon's sequences to choose its next move in the fight with the Mummymon: it brings them in one at a
-- time where it stands, up to 12 alive, with other values for each difficulty. When a Mummymon has asked for magic
-- (mag_e_mummy.lua), Pharaohmon casts; otherwise it summons or waits. What the sequences SQ_ITEM1, 3, 5 and 6 look
-- like is not known.

-- g_magic 1: a Mummymon has asked for magic, set in mag_e_mummy.lua. It stays 1 until Pharaohmon has cast.
if not g_magic then
    g_magic = 0
end
-- g_switch 1: Pharaohmon has taken up that request, so that it does not answer it twice.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11 are one switch for each Mummymon, set in mag_e_mummy.lua. Here they only get a first value; neither
-- script asks for them.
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
-- From SQ_ENTR, when Pharaohmon comes in: no request is taken up yet.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- From SQ_ITEM: counts the living Mummymon. With room for another it goes on to SQ_ITEM1, with all 12 there to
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
-- From SQ_ITEM2: brings in one Mummymon, the first number that is free, at Pharaohmon's own place and direction.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            -- Difficulty 0 normal, 1 hard, 2 very hard. The two whole numbers differ for each: the row in the table
            -- of enemies, then the HP the Mummymon starts with.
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
-- From SQ_WAIT: chooses the next move by whether there is room for a Mummymon and whether a request for magic is
-- open. 'check' looks only at the room, 'magic' only at the request.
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
    -- Room and an open request: SQ_ITEM6. Room only: SQ_ITEM5. Request only: the magic SQ_MAGC. Neither: go on
    -- waiting.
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
-- From SQ_WAIT too: only looks for an open request, and casts if there is one and a Mummymon is alive.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- From SQ_MAGC1, in the casting: the request is done, so a Mummymon may ask again.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
