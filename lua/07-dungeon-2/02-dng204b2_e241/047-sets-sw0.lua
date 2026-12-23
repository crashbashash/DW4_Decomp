-- mag_e_mummy.lua
-- Called by a Mummy's sequences, meant to let only one of up to twelve Mummies cast magic at a time. SQ_SMAGC,
-- SQ_MMAGC and SQ_LMAGC call it with 'request', which turns on that Mummy's own switch if no magic is under way;
-- SQ_NENTR calls it with 'reset', which turns it off. By this text alone no request is ever granted; whether
-- something else sets the missing values is not known.
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 while some Mummy's magic is under way. It is only set here, never cleared after a cast; what clears it
-- is not known.
if not g_magic then
    g_magic = 0
end
-- g_switch at 1 is put back to 0 at the next call. It gets no first value here, and while it has none no request is
-- granted. What sets it is not known.
if g_switch == 1 then
    g_switch = 0
end
-- g_sw0 to g_sw11 are one switch for each copy of the Mummy: 1 means its request was granted. hit_e_mummy.lua, which
-- runs when a Mummy is hit, reads them.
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
-- Request: granted only when no other magic is under way; a refused Mummy's switch stays as it was.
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
-- Reset: clears only this Mummy's switch, not g_magic.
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
