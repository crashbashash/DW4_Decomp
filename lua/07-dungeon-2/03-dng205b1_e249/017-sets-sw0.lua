-- mag_e_mummy.lua
-- Called by a Mummy's sequences, meant to let only one of up to twelve Mummies cast at a time. A "request" from a
-- casting sequence is granted if g_magic and g_switch are both 0, and sets that Mummy's own switch g_sw0 to g_sw11; a
-- "reset", when a Mummy appears, clears its switch. Nothing here frees g_magic again, and whether another script does
-- is not known.
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 once a request was granted. It is never set back to 0 here, so without help from another script only
-- one request is granted per visit.
if not g_magic then
    g_magic = 0
end
-- g_switch is not created here. While it has no value, no request below is granted; who sets it to 1 is not known. A
-- 1 is turned into 0 at the next call, which allows a request.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each Mummy, 1 when its request was granted. Nothing here acts on them; who reads them is not known.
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
-- "request" comes from the three casting sequences SQ_SMAGC, SQ_MMAGC and SQ_LMAGC, so the sequence is already
-- playing. Whether a refused request stops the magic is not known.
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
-- "reset" comes from SQ_NENTR, when the Mummy appears. It clears only its own switch, not g_magic.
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
