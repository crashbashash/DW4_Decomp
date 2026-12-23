-- ahp_e_minotaru.lua
-- Lets a Minotarumon heal itself: when its magic sequence calls "aid", it regains half of its maximum HP. For each of
-- copies 0 to 3, g_lifeaid0 to 3 keep how far this is: 0 not yet, 1 begun, 2 done. The healing here does not depend
-- on that state; whether another script asks for it is not known.

-- One state for each copy, made at the first call. They are globals, so they last until the stage is left.
if not g_lifeaid0 then
    g_lifeaid0 = 0
end
if not g_lifeaid1 then
    g_lifeaid1 = 0
end
if not g_lifeaid2 then
    g_lifeaid2 = 0
end
if not g_lifeaid3 then
    g_lifeaid3 = 0
end
-- "setaid" is called when the enemy appears (SQ_ENTR, SQ_NENTR): this copy has not healed yet.
if be:MDLisCallName("setaid") == 1 then
    if be:MDLgetRamNo() == 0 then
        g_lifeaid0 = 0
    elseif be:MDLgetRamNo() == 1 then
        g_lifeaid1 = 0
    elseif be:MDLgetRamNo() == 2 then
        g_lifeaid2 = 0
    elseif be:MDLgetRamNo() == 3 then
        g_lifeaid3 = 0
    end
-- "switch" is called from its standing sequence SQ_WAIT: state 1. It is set even if the copy has healed before, so 2
-- lasts only until it stands again. Why is not known.
elseif be:MDLisCallName("switch") == 1 then
    if be:MDLgetRamNo() == 0 then
        g_lifeaid0 = 1
    elseif be:MDLgetRamNo() == 1 then
        g_lifeaid1 = 1
    elseif be:MDLgetRamNo() == 2 then
        g_lifeaid2 = 1
    elseif be:MDLgetRamNo() == 3 then
        g_lifeaid3 = 1
    end
-- "aid" is called from SQ_MAGIC. The HP are given whatever the state is, so nothing here limits it to one healing;
-- only the step from 1 to 2 depends on the state.
elseif be:MDLisCallName("aid") == 1 then
    be:MDLaddHp(be:MDLgetMHp() / 2)
    if be:MDLgetRamNo() == 0 and g_lifeaid0 == 1 then
        g_lifeaid0 = 2
    elseif be:MDLgetRamNo() == 1 and g_lifeaid1 == 1 then
        g_lifeaid1 = 2
    elseif be:MDLgetRamNo() == 2 and g_lifeaid2 == 1 then
        g_lifeaid2 = 2
    elseif be:MDLgetRamNo() == 3 and g_lifeaid3 == 1 then
        g_lifeaid3 = 2
    end
end
