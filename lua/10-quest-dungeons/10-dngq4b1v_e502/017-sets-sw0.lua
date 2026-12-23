-- mag_e_mummy.lua
-- Keeps the marks meant to let one Mummymon at a time cast. The casting sequences SQ_SMAGC, SQ_MMAGC and SQ_LMAGC
-- call it with 'request', which marks that mummy if no cast was granted yet; SQ_NENTR calls it with 'reset', which
-- clears the mark. It stops no cast itself. hit_e_mummy.lua reads the marks only for a healing hit of kind 90026, and
-- no hit box in the game has that kind.
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 once a cast was granted, and blocks all further requests. It is not set back to 0 here or in
-- hit_e_mummy.lua; where that happens is not known.
if not g_magic then
    g_magic = 0
end
-- hit_e_mummy.lua lets a mummy heal only while g_switch is 1. Any call turns it off, so a 1 never blocks the request
-- below. Where it is set to 1, and why it is cleared here, is not known.
if g_switch == 1 then
    g_switch = 0
end
-- One mark for each copy of the mummy: 0 nothing, 1 its cast was granted, 2 already hit since then (set by
-- hit_e_mummy.lua).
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
if be:MDLisCallName("request") == 1 then
    -- g_switch gets its first value 0 in hit_e_mummy.lua; as long as it has none, no request is granted.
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
-- Clears only this mummy's own mark; g_magic stays as it is.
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
