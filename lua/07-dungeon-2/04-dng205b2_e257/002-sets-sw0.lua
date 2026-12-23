-- mag_e_mummy.lua
-- Called by a Mummy's own sequences, meant to let one of up to twelve cast at a time. The magic sequences (SQ_SMAGC,
-- SQ_MMAGC, SQ_LMAGC) call it with 'request', which can mark this Mummy as the one whose turn it is; SQ_NENTR calls
-- it with 'reset', which takes the mark away. The marks are read by hit_e_mummy.lua when a Mummy is hit; nothing here
-- stops a cast that got no mark.
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 once a request was granted. It is not set back to 0 here, nor in the hit scripts of Mummy and
-- Pharaohmon; why is not known. So at most one request is granted per visit.
if not g_magic then
    g_magic = 0
end
-- While g_switch is 1, hit_e_mummy.lua allows its healing hit; any call from a Mummy ends that. Neither script sets
-- it to 1, and what was meant to is not known.
if g_switch == 1 then
    g_switch = 0
end
-- The marks of Mummies 0 to 11: 0 none, 1 magic granted. hit_e_mummy.lua makes a 1 into a 2 at the next hit.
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
    -- g_switch gets no first value here: until a hit script has made it 0 it is nil, and requests are not granted.
    if g_magic == 0 and g_switch == 0 then
        -- A grant only sets these variables. A refused Mummy is told nothing and its sequence is not changed here;
        -- whether its magic still takes effect is not known.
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
-- Clears only this Mummy's mark, not g_magic, so no other Mummy gets a turn by it.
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
