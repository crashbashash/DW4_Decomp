-- mag_e_mummy.lua
-- Called by a Mummy's own sequences: with 'request' when it casts magic, with 'reset' in SQ_NENTR. Meant to let one
-- of up to twelve Mummies at a time have its request granted, by setting its switch g_sw0 to g_sw11. Only
-- hit_e_mummy.lua reads these, for a healing by a kind of hit that no hit box has, so the casting itself is not held
-- back.
local ramNo = be:MDLgetRamNo()
-- 1 once a request has been granted. Neither 'reset' nor hit_e_mummy.lua clears it, so by these two scripts only one
-- request is granted per stay.
if not g_magic then
    g_magic = 0
end
-- g_switch is created by hit_e_mummy.lua at the first hit on a Mummy. Until then it is nil and no request is granted.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each copy of the Mummy: 1 request granted; hit_e_mummy.lua makes it 2 at the next hit.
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
-- Asked for by the casting sequences SQ_SMAGC, SQ_MMAGC and SQ_LMAGC.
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
-- Takes back only this Mummy's own switch; g_magic stays as it is.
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
