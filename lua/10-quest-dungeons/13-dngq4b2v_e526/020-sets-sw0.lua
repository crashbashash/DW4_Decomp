-- mag_e_mummy.lua
-- Lets only one of up to twelve Mummies at a time ask for magic, which Pharaohmon then answers (cal_e_pharaoh.lua).
-- The casting sequences SQ_SMAGC, SQ_MMAGC and SQ_LMAGC call it with 'request'; SQ_NENTR, with which a Mummy appears,
-- calls it with 'reset' to clear that Mummy's own switch.
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 while a Mummy's request is open. cal_e_pharaoh.lua sets it back to 0 when Pharaohmon has answered
-- (SQ_MAGC1); nothing here does.
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 while Pharaohmon answers. cal_e_pharaoh.lua gives it its first value and sets it to 1; any Mummy's
-- call of this script puts it back to 0.
if g_switch == 1 then
    g_switch = 0
end
-- g_sw0 to g_sw11: one switch for each Mummy, 1 when its request was granted. hit_e_mummy.lua uses them too.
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
-- Granted only if no request is open (g_magic 0). g_switch cannot be 1 here, as it was just cleared above; but until
-- cal_e_pharaoh.lua has run once it is nil and every request is refused.
if be:MDLisCallName("request") == 1 then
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
-- Only this Mummy's own switch is cleared; g_magic stays as it is, so 'reset' alone does not let the next Mummy ask.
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
