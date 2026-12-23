-- cal_e_pharaoh.lua
-- Chooses Pharaohmon's moves in its fight together with the Mummymon. Its sequences call it with a word: on entering,
-- while standing, before and during a summoning, and in its magic. It brings in one Mummymon at a time, up to 12
-- alive, in a different version for each difficulty, and lets Pharaohmon cast when g_magic asks for it.

-- g_magic 1: a casting is wanted. Here it is only set back to 0. It belongs to mag_e_mummy, the Mummymon's script for
-- casting in turn.
if not g_magic then
    -- No mag_e_mummy is known among this stage's scripts, so whether anything here ever sets g_magic to 1 is not
    -- known. If nothing does, the magic branches below never run.
    g_magic = 0
end
-- g_switch 1: Pharaohmon has already been sent into its magic, so it is not sent again before 'reset'.
if not g_switch then
    g_switch = 0
end
-- g_sw0 to g_sw11, one for each possible Mummymon, are only created here and not used further down. They too belong
-- to mag_e_mummy, which keeps in them whose turn to cast it is.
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
-- 'stset', from the entrance SQ_ENTR: no magic is under way at the start.
if be:MDLisCallName("stset") == 1 then
    if g_switch == 1 then
        g_switch = 0
    end
-- 'check', from SQ_ITEM: is there room for another Mummymon? SQ_ITEM1 if fewer than 12 are alive, SQ_ITEM3 if all 12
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
-- 'gen', from SQ_ITEM2: the first free copy of the Mummymon appears at Pharaohmon's own place and facing the same
-- way.
elseif be:MDLisCallName("gen") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 0 then
            -- Difficulty 0 normal, 1 hard, 2 very hard. Each has its own two numbers for the new Mummymon, both
            -- higher the harder it is: its row in the table of enemies, then the HP it starts with.
            if be:SYSgetDifficulty() == 0 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<116>/I<149>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 1 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<120>/I<896>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            elseif be:SYSgetDifficulty() == 2 then
                be:sd("MODELCTRL", "e_mummy", ramNo, "GENERATE", "SQ_NENTR/I<124>/I<2738>/" .. be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
            end
            -- Only one Mummymon for each call.
            break
        end
    end
-- 'mck', from the standing sequence SQ_WAIT: chooses the next move by the number of living Mummymon and by whether
-- magic is wanted.
elseif be:MDLisCallName("mck") == 1 then
    local count = 0
    local local_1 = 0
    local local_2
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 then
            count = count + 1
            -- Magic counts as wanted only if at least one Mummymon is alive and none has been started yet.
            if g_magic == 1 and g_switch == 0 then
                local_1 = 1
            end
        end
    end
    -- Room and magic wanted: SQ_ITEM6, which counts as a casting begun (g_switch). Room only: SQ_ITEM5. Magic only:
    -- SQ_MAGC. Neither: stand. How SQ_ITEM5 and SQ_ITEM6 look different is not known.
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
-- 'magic', also from SQ_WAIT: looks only at the magic, without thinking of new Mummymon.
elseif be:MDLisCallName("magic") == 1 then
    local local_0
    for ramNo = 0, 11 do
        if be:MDLisLive("e_mummy", ramNo) == 1 and g_magic == 1 and g_switch == 0 then
            g_switch = 1
            be:sd("MODELCTRL", "e_pharaoh", be:MDLgetRamNo(), "SQ_MAGC", 0)
            break
        end
    end
-- 'reset', from SQ_MAGC1: the casting is done, so the next one can be asked for.
elseif be:MDLisCallName("reset") == 1 and g_magic == 1 and g_switch == 1 then
    g_switch = 0
    g_magic = 0
end
