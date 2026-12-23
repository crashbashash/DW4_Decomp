-- mag_e_mummy.lua
-- Called by a Mummy's own sequences. When it begins to cast (request), it sets that Mummy's switch, but only if no
-- request was granted before; when it enters (reset), it clears the switch. The switches g_sw0 to g_sw11, one for
-- each of twelve Mummies, are read by hit_e_mummy.lua when a Mummy is hit. The cast itself goes on either way.
local ramNo = be:MDLgetRamNo()
-- g_magic: 1 once a request has been granted, which bars all others. It looks meant to let one Mummy cast at a time,
-- but nothing here sets it back to 0.
if not g_magic then
    g_magic = 0
end
-- g_switch must be 0 for a request to be granted. It has no first value here; hit_e_mummy.lua and hit_e_pharaoh.lua
-- give it 0, and until then every request is refused.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each Mummy: 0 nothing, 1 request granted; hit_e_mummy.lua makes it 2 at the next hit.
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
-- Sent by the casting sequences SQ_SMAGC, SQ_MMAGC and SQ_LMAGC. A refusal has no effect here: the script does not
-- stop the sequence.
if be:MDLisCallName("request") == 1 then
    if g_magic == 0 and g_switch == 0 then
        -- All a grant changes is g_magic and this Mummy's switch, which matters only to hit_e_mummy.lua at a later
        -- hit.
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
-- Sent by the sequence SQ_NENTR. Clears only this Mummy's switch; g_magic stays as it is, and hit_e_mummy.lua does
-- not clear it either. Why is not known.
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
