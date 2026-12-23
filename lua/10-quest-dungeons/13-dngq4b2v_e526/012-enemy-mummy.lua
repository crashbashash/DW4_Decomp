-- cal_e_pharaoh.lua
-- Called by Pharaohmon's sequences, each time with a word that says what is to be done. It brings in Mummies one at a
-- time, up to 12 alive, and chooses his next move: summon another, answer a Mummy's request for magic, or wait.

-- g_magic is 1 while a Mummy's request for magic is open; the Mummies ask through mag_e_mummy.lua.
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 while Pharaohmon is answering that request, so that he does not begin twice.
if not g_switch then
    g_switch = 0
end
-- One variable for each of the twelve Mummies, only prepared here; mag_e_mummy.lua and hit_e_mummy.lua use them.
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
-- Called when he enters (SQ_ENTR): no magic is being answered yet.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- Called from SQ_ITEM: counts the living Mummies. SQ_ITEM1 follows while there is room for another, SQ_ITEM3 when all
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
-- Called from SQ_ITEM2: the first Mummy number that is free appears at Pharaohmon's own place and direction.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            if be:SYSgetDifficulty() == 0 then
                -- The two numbers after the sequence are the Mummy's row in the table of enemies and the HP it starts
                -- with. Both rise with the difficulty (normal, hard, very hard).
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<116>/I<149>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 1 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<120>/I<896>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 2 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<124>/I<2738>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            end
            break
        end
    end
-- Called from SQ_WAIT to choose the next move, by the number of living Mummies and whether one has asked for magic.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            -- local_1 becomes 1 when a request is open, nobody is answering it yet and at least one Mummy lives.
            if g_magic == 1 and g_switch == 0 then
                local_1 = 1
            end
        end
    end
    -- Room for a Mummy and magic wanted: SQ_ITEM6. Only room: SQ_ITEM5. Only magic: SQ_MAGC. Neither: wait. How ITEM5
    -- and ITEM6 look is not known.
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
-- Also called from SQ_WAIT. Unlike 'mck' it never summons: it looks only for an open request and answers it with
-- magic.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- Called from SQ_MAGC1: the request has been answered, so the next Mummy may ask. What the magic does for the Mummy
-- is not known.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
