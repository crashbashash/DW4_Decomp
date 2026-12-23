-- mag_e_mummy.lua
-- Called by a Mummymon's sequences so that only one of up to twelve has a request for magic open at a time. The magic
-- sequences (SQ_SMAGC, SQ_MMAGC, SQ_LMAGC) make the request, which Pharaohmon answers with its own magic in
-- cal_e_pharaoh.lua; a Mummymon that enters (SQ_NENTR) clears its own switch.
local ramNo = be:MDLgetRamNo()
-- 1 while a request is open. Pharaohmon's script clears it during its magic (SQ_MAGC1), not the 'reset' below.
if not g_magic then
    g_magic = 0
end
-- g_switch is 1 once Pharaohmon has begun to answer; any call from a Mummymon sets it back. Pharaohmon's script
-- creates it.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each of the 12 copies. Neither this nor Pharaohmon's script acts on their values.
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
    -- Granted only if no request is open. Until Pharaohmon's script has created g_switch, no request is granted at
    -- all.
    if g_magic == 0 and g_switch == 0 then
        g_magic = 1
        -- Notes which copy has made the request.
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
-- A Mummymon has just entered: the switch of its copy is cleared, in case an earlier one with that number left it on.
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
