-- ahp_e_minotaru.lua
-- Called by Minotarumon's sequences to handle its self-healing: in SQ_MAGIC the call 'aid' gives it back half of its
-- maximum HP. For each of up to four copies it also keeps a state in g_lifeaid0 to g_lifeaid3: 0 not yet, 1 ready, 2
-- healed. The state decides nothing here; the choice of SQ_MAGIC is not made in this file.

-- One state for each copy of the enemy; it lasts until the stage is left. Whether another script, such as
-- hit_e_minotaru.lua, reads it is not known from here.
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
-- Called when the enemy appears (SQ_ENTR, SQ_NENTR): the state goes back to 0, as a new enemy may take over the
-- copy's number.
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
-- Called from its standing sequence SQ_WAIT: state 1. The old state is not asked for, so a 2 becomes 1 again too.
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
-- Called from SQ_MAGIC. The healing itself does not depend on the state; only a state of 1 is moved on to 2.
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
