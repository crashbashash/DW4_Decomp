-- first.lua
-- Runs when the stage begins, after start.lua: starts its sounds, brings the players in and fades the picture in. On
-- the first arrival by the ordinary way it plays a scene that starts enemy group 1 and introduces its enemy Sukamon
-- (e_scum) in an info window. Flag 300 remembers that this scene was shown.
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "DG_CAVE1")
-- Entrance 1: the players, hidden by start.lua, appear one after another. No introduction scene, and flag 300 is not
-- touched.
if be:PLAYERgetPos() == 1 then
    funcStageIn("trans")
-- Flag 300: the introduction was already shown. The players only walk in; enemy group 1 is then started by
-- matg01.lua.
elseif be:FLGisOn(300) == 1 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
else
    -- funcPlayerStatusSet below uses this: the status panels open 389 frames later, so that they wait for the scene.
    g_delayTime = 430
    be:FLGset(300, 1)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Ddc101b2a", 75)
    -- Waits until the scene's camera is running, then starts enemy group 1.
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("GENERATER", nil, -1, "START", "GENE-01", 30)
    -- As soon as a Sukamon is there, they are made to stand still for the introduction.
    be:DMchkSD("MODELCTRL", "e_scum", -1, "ISRUN", "==0")
    be:DMsetSD("ENEMY", "e_scum", -1, "OFCTRL")
    -- The four texts of the info window: name, type, a third short line, and the description.
    mswk63048 = "DMINFOFONT01/font00/I<9>"
    mswk63049 = "DMINFOFONT02/font00/I<10>"
    mswk63050 = "DMINFOFONT02/font01/I<11>"
    mswk63051 = "DMINFOFONT02/font02/I<12>"
    funcOpenDigimonInfoWin(mswk63048, mswk63049, mswk63050, mswk63051, 30)
    -- Once the window is there, the usual camera comes back 225 frames later; when the window is gone, players and
    -- enemies are released.
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 225)
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    be:DMsetSD("ENEMY", "e_scum", -1, "ONCTRL")
    be:DMrun()
end
funcPlayerStatusSet()
-- Shows every switchable part of the stage's picture; ALLON takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
