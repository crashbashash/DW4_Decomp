-- mag_e_mummy.lua
-- Called by a Mummymon's sequences so that only one request for magic is open at a time. A request, made when it
-- casts, is granted if none is open; Pharaohmon answers it in cal_e_pharaoh.lua by playing SQ_MAGC or SQ_ITEM6, and
-- that script then clears g_magic. A reset, made when a Mummymon appears, clears that one's own switch. Which magic
-- Pharaohmon casts in answer is not shown here.
local ramNo = be:MDLgetRamNo()
-- g_magic 1: a request is open. It is set back in cal_e_pharaoh.lua, once Pharaohmon has cast.
if not g_magic then
    g_magic = 0
end
-- g_switch 1: Pharaohmon has taken up the request; each call here sets it back to 0. cal_e_pharaoh.lua or
-- hit_e_mummy.lua first creates it; until then no request is granted.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each of the twelve Mummymon: 1 when its request was granted. hit_e_mummy.lua reads them and sets 2
-- at the first hit after that, for a healing that is never reached.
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
-- From SQ_SMAGC, SQ_MMAGC and SQ_LMAGC, its three casting sequences.
if be:MDLisCallName("request") == 1 then
    -- A request made while another is open is dropped, not kept for later. A g_switch of 1 was already set to 0
    -- above, so it does not stop a request.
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
-- From SQ_NENTR, when it appears: a new Mummymon does not keep the switch of the one that had its number before.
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
