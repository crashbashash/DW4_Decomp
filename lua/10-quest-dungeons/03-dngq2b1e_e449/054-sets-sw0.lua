-- mag_e_mummy.lua
-- Sees to it that of up to twelve Mummymon only one at a time gets leave for its magic. Its casting sequences, which
-- follow a wound, call it with 'request', which gives leave if no magic is under way; its sequence SQ_NENTR calls it
-- with 'reset', which takes that Mummymon's leave away.
local ramNo = be:MDLgetRamNo()
-- g_magic is 1 while a magic is under way. It is never set back to 0 here, not even by 'reset'; which script does
-- that is not known from the material at hand.
if not g_magic then
    g_magic = 0
end
-- A g_switch of 1 is set back to 0 by any call, so it holds up nothing in this script. cal_e_pharaoh.lua sets it;
-- what it stands for is not known. It gets no first value here.
if g_switch == 1 then
    g_switch = 0
end
-- One switch for each copy of the model, 0 to 11: 1 means that this Mummymon has leave to cast. This script only sets
-- them; which script reads them is not known.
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
    -- Leave is given only if both are 0. While g_switch has no value yet, a request is refused.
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
-- Clears only this Mummymon's own switch. g_magic stays as it is, so 'reset' alone does not let another one cast; why
-- is not known.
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
