-- mag_e_mummy.lua
-- Called by a Mummymon's sequences so that only one at a time has a request for magic open. The casting sequences
-- SQ_SMAGC, SQ_MMAGC and SQ_LMAGC send the request, which Pharaohmon answers with his own magic (cal_e_pharaoh.lua);
-- SQ_NENTR, with which he brings in a new Mummymon, clears that one's switch. What the magic does is not shown here.

-- Which copy of the Mummy is calling, 0 to 11; each has its own switch, g_sw0 to g_sw11.
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 while a Mummy's request is open. It is set here and goes back to 0 in cal_e_pharaoh.lua, when
-- Pharaohmon has cast (SQ_MAGC1).
if not g_magic then
    g_magic = 0
end
-- cal_e_pharaoh.lua creates g_switch and sets it to 1 when Pharaohmon takes up a request. Every call from a Mummy
-- puts it back to 0, even while he is still answering; why is not known.
if g_switch == 1 then
    g_switch = 0
end
-- First call in this stay: all twelve switches start at 0. Who reads them is not shown here; cal_e_pharaoh.lua only
-- creates them.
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
-- A Mummy begins to cast: it gets the turn only if nobody has it. Otherwise its switch stays as it is.
if be:MDLisCallName("request") == 1 then
    -- Until cal_e_pharaoh.lua has run once, g_switch has no value, so no request is granted.
    if g_magic == 0 and g_switch == 0 then
        g_magic = 1
        if ramNo == 0 then
            g_sw0 = 1
        elseif ramNo == 1 then
            g_sw1 = 1
        elseif ramNo == 2 then
            g_sw2 = 1
        elseif ramNo == 3 then
            g_sw3 = 1
        elseif ramNo == 4 then
            g_sw4 = 1
        elseif ramNo == 5 then
            g_sw5 = 1
        elseif ramNo == 6 then
            g_sw6 = 1
        elseif ramNo == 7 then
            g_sw7 = 1
        elseif ramNo == 8 then
            g_sw8 = 1
        elseif ramNo == 9 then
            g_sw9 = 1
        elseif ramNo == 10 then
            g_sw10 = 1
        elseif ramNo == 11 then
            g_sw11 = 1
        end
    end
-- Clears only this Mummy's switch; g_magic is left as it is.
elseif be:MDLisCallName("reset") == 1 then
    if ramNo == 0 then
        g_sw0 = 0
    elseif ramNo == 1 then
        g_sw1 = 0
    elseif ramNo == 2 then
        g_sw2 = 0
    elseif ramNo == 3 then
        g_sw3 = 0
    elseif ramNo == 4 then
        g_sw4 = 0
    elseif ramNo == 5 then
        g_sw5 = 0
    elseif ramNo == 6 then
        g_sw6 = 0
    elseif ramNo == 7 then
        g_sw7 = 0
    elseif ramNo == 8 then
        g_sw8 = 0
    elseif ramNo == 9 then
        g_sw9 = 0
    elseif ramNo == 10 then
        g_sw10 = 0
    elseif ramNo == 11 then
        g_sw11 = 0
    end
end
