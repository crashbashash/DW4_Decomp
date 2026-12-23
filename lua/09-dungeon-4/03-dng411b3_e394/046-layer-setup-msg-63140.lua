-- first.lua
-- Runs when the stage begins: starts its sounds, brings the players in and fades in the picture. While flag 303
-- (e_rare already introduced) is off, an arrival other than at entrance 1 sets it and plays a scene that introduces
-- the enemy e_rare, Raremon, with an information window.
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "DG_CAVE4")
-- Entrance 1 uses the helper for the players' entrance with the kind 'trans' and never plays the introduction; flag
-- 303 then stays as it is. Why is not shown here.
if be:PLAYERgetPos() == 1 then
    funcStageIn("trans")
-- Raremon was introduced on an earlier visit: the players only walk in.
elseif be:FLGisOn(303) == 1 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
else
    -- 430 frames are about 7 seconds, set only when the introduction plays. Nothing here reads it; which helper does
    -- is not known.
    g_delayTime = 430
    be:FLGset(303, 1)
    -- The introduction: the players walk in and wait while the camera goes over to the scene's view.
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Ddc411b3a", 75)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    -- INTRO-01 is the enemy group that brings the Raremon to be shown; the scene waits until it is there and keeps it
    -- still.
    be:DMsetSD("GENERATER", nil, -1, "START", "INTRO-01", 30)
    be:DMchkSD("MODELCTRL", "e_rare", -1, "ISRUN", "==0")
    be:DMsetSD("ENEMY", "e_rare", -1, "OFCTRL")
    -- The four texts of the information window: name, kind, attack and description.
    mswk63140 = "DMINFOFONT01/font00/I<9>"
    mswk63141 = "DMINFOFONT02/font00/I<10>"
    mswk63142 = "DMINFOFONT02/font01/I<11>"
    mswk63143 = "DMINFOFONT02/font02/I<12>"
    funcOpenDigimonInfoWin(mswk63140, mswk63141, mswk63142, mswk63143, 30)
    -- Waits until the window is there, gives the usual camera back 225 frames later, then waits until the window is
    -- gone.
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 225)
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    be:DMsetSD("ENEMY", "e_rare", -1, "ONCTRL")
    -- This Raremon was there only for the introduction, so it vanishes.
    be:DMsetSD("ENEMY", "e_rare", -1, "SQ_ERAS")
    be:DMrun()
end
-- From here on for every kind of arrival. This helper opens the players' status panels.
funcPlayerStatusSet()
-- ALLON shows every part of the stage's picture; it takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
