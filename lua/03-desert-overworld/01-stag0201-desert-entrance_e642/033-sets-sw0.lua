-- mag_e_mummy.lua
-- Called by a Mummy's sequences, meant to let only one of up to twelve Mummies cast at a time. The casting sequences
-- call it with 'request', which sets that Mummy's own switch if no magic is under way; SQ_NENTR calls it with
-- 'reset', which clears the switch. The lock works only if another script sets g_switch and clears g_magic; whether
-- one does is not known.
local ramNo = be:MDLgetRamNo()
-- g_magic: 1 while a Mummy's magic is under way. It is only set here, never cleared; where it goes back to 0 is not
-- known.
if not g_magic then
    g_magic = 0
end
-- g_switch gets no first value here: until another script sets it, it is nil and every request below is refused. A 1
-- is turned into 0; who sets it is not known.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each copy of the Mummy, 0 to 11: 1 means that its request was granted. All start at 0. Nothing here
-- acts on them; which script reads them is not known.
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
-- 'request' comes from the casting sequences SQ_SMAGC, SQ_MMAGC and SQ_LMAGC; the small and the large one follow a
-- wound that took the Mummy's HP below a certain part.
if be:MDLisCallName("request") == 1 then
    -- Granted only if no other Mummy's magic is under way and g_switch is exactly 0; otherwise nothing is set. After
    -- one grant all others are refused until g_magic is cleared elsewhere.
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
-- 'reset' comes from the sequence SQ_NENTR: only this Mummy's own switch is cleared, g_magic stays as it is. What the
-- Mummy does in SQ_NENTR is not known.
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
