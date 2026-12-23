-- mag_e_mummy.lua
-- Called by a Mummy's own sequences: its three magic sequences send 'request', SQ_NENTR, with which Pharaohmon brings
-- it in, sends 'reset'. A granted request makes Pharaohmon answer with magic of his own (cal_e_pharaoh.lua); only one
-- is granted until he has done so. The Mummy's switch marks it as the one that hit_e_mummy.lua would let a special
-- hit heal.

-- Which Mummy is calling, 0 to 11; each has its own switch g_sw0 to g_sw11.
local ramNo = be:MDLgetRamNo()
-- g_magic: 1 once a request was granted. It is not cleared here, not even by a reset; cal_e_pharaoh.lua does so when
-- Pharaohmon has answered. Without that no other request is granted.
if not g_magic then
    g_magic = 0
end
-- g_switch: 1 while Pharaohmon answers the magic; the healing hit in hit_e_mummy.lua needs it. Any call from a
-- Mummy's sequence ends that state.
if g_switch == 1 then
    g_switch = 0
end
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
-- Sent by the small, middle and large magic. The Mummy is not told whether the request was granted; the grant only
-- sets the variables that the other two scripts read.
if be:MDLisCallName("request") == 1 then
    -- g_switch is not prepared here but in hit_e_mummy.lua and cal_e_pharaoh.lua; as long as no script has set it, no
    -- request is granted.
    if g_magic == 0 and g_switch == 0 then
        g_magic = 1
        -- 1 means request granted; hit_e_mummy.lua turns it into 2 at the next hit on this Mummy.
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
-- A newly arrived Mummy takes over the number of one that is gone, so its switch is cleared.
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
