-- bck_f_devl3.lua
-- Called by Devimon's sequences SQ_BINDCK, SQ_FLYON and SQ_LAND: on a check, ends his bound state once the bind has
-- worn off, otherwise lets him wait on. Also records in g_FIYCHACK whether he is flying or on the ground;
-- hit_f_devl3.lua reads it and gives him no damage, sleep or bind while he flies.
if not g_FIYCHACK then
    g_FIYCHACK = 0
end
-- From SQ_BINDCK: is he still bound?
if be:MDLisCallName("CHACK") == 1 then
    if be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 0 then
        -- 0 is not bound; hit_f_devl3.lua sets 3 when a bind takes. SQ_BEND shows nothing: he takes up his usual way
        -- of moving again and stands.
        g_FBSwitch = 0
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_BEND", 0)
    else
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_WAIT", 0)
    end
-- No sequence is listed as calling with FLYSET. It sets the same as GROUND, so he can be hurt; why is not known.
elseif be:MDLisCallName("FLYSET") == 1 then
    g_FIYCHACK = 0
-- From SQ_LAND: he is on the ground and can be hurt again.
elseif be:MDLisCallName("GROUND") == 1 then
    g_FIYCHACK = 0
-- From SQ_FLYON: he is flying, and hits do him no damage.
elseif be:MDLisCallName("FLY") == 1 then
    g_FIYCHACK = 1
end
