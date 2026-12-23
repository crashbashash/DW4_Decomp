-- first.lua
-- Begins the stage: starts its sounds, brings the players in and fades the picture in. On the first visit by any
-- entrance but 1, it sets flag 301 (Minotarumon has been introduced) and plays a scene that shows him with an info
-- window. Later visits skip the scene.
local local_0
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("SOUND", nil, -1, "PLAY", "DG_CAVE2")
-- Entrance 1: start.lua has hidden the players, and funcStageIn makes them appear. No introduction is played here.
-- Which way leads to entrance 1 is not known.
if be:PLAYERgetPos() == 1 then
    funcStageIn("trans")
-- Flag 301: Minotarumon has already been introduced. The players only walk in.
elseif be:FLGisOn(301) == 1 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            -- SETMETAL makes the player's attacks get slower and slower, here from 60 frames later. The healing place
            -- of matc01.lua ends it for whoever steps on it.
            be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL", 60)
        end
    end
else
    -- First visit. g_delayTime, here 430, is read by func.lua, the stage's library of helper functions; what exactly
    -- it delays is not shown here.
    g_delayTime = 430
    be:FLGset(301, 1)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 60)
    -- The scene: the players walk in, then the camera of this stage's introduction takes over.
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "dng204b2", 75)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    -- INTRO-01 is the enemy group that puts a Minotarumon there for this scene. The scene waits until he is there and
    -- makes him stand still.
    be:DMsetSD("GENERATER", nil, -1, "START", "INTRO-01", 30)
    be:DMchkSD("MODELCTRL", "e_minotaru", -1, "ISRUN", "==0")
    be:DMsetSD("ENEMY", "e_minotaru", -1, "OFCTRL")
    -- The info window about him: name, kind of Digimon, his attack and a description.
    mswk63108 = "DMINFOFONT01/font00/I<9>"
    mswk63109 = "DMINFOFONT02/font00/I<10>"
    mswk63110 = "DMINFOFONT02/font01/I<11>"
    mswk63111 = "DMINFOFONT02/font02/I<12>"
    funcOpenDigimonInfoWin(mswk63108, mswk63109, mswk63110, mswk63111, 30)
    -- Waits until the window is there, orders the usual camera back 225 frames later, and waits until the window is
    -- gone.
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 225)
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
    -- The players can act again, and from here on their attacks get slower as on later visits.
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL")
        end
    end
    -- The Minotarumon of the introduction vanishes again: he was only there to be shown. The enemies to fight come
    -- from the groups that the areas start (matg scripts).
    be:DMsetSD("ENEMY", "e_minotaru", -1, "ONCTRL")
    be:DMsetSD("ENEMY", "e_minotaru", -1, "SQ_ERAS")
    be:DMrun()
end
-- On every visit: the players' status panels, the prepared parts of the stage's picture (SWITCHCTRL), all layers
-- visible, and the fade from black.
funcPlayerStatusSet()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
