-- mag_e_mummy.lua
-- Called by a Mummy's sequences so that only one of up to twelve Mummies is granted a cast at a time. Its three magic
-- sequences send a request, which sets this Mummy's own switch if no cast is granted yet; SQ_NENTR sends a reset,
-- which clears the switch. hit_e_mummy.lua reads the switches. The next cast is granted only after Pharaohmon has
-- answered with magic (cal_e_pharaoh.lua).
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 once a cast has been granted. Only cal_e_pharaoh.lua sets it back to 0, when Pharaohmon answers with
-- its magic; without that no further cast is granted.
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 once Pharaohmon has answered the cast. At 1 it also allows the healing in hit_e_mummy.lua; every call
-- here ends that. Its first value 0 comes from that script or cal_e_pharaoh.lua.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each copy of the Mummy, 0 to 11: 1 is a granted cast; hit_e_mummy.lua makes it 2 at the next hit.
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
-- Sent by SQ_SMAGC, SQ_MMAGC and SQ_LMAGC, the small, middle and large magic.
if be:MDLisCallName("request") == 1 then
    -- While g_switch has no value yet, this fails and nothing is granted. What a Mummy without a grant does on the
    -- screen is not shown here.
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
-- Sent by SQ_NENTR, with which Pharaohmon's summoned Mummies enter: the new one does not keep the switch of an
-- earlier one. g_magic stays as it is.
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
