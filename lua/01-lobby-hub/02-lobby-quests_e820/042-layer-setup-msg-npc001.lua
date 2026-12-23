-- first.lua
-- Runs when the stage begins. On the first visit, while flag 501 is off, it plays the opening scene: the players
-- arrive, a Digi-Elf welcomes them as new D.S.G. members, tells of the server's error and the closed gate, and a
-- message calls them to Commander Ophanimon. It sets flags 501 (opening scene seen) and 508 (the first death still
-- brings an explanation). Later it only brings the players in.

-- NOGATEDISK 0: the Gate Disk may be used here; 1 would forbid it.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<0>")
-- Three texts for the speaker's name window. This script does not use them again itself; whether a helper or a later
-- talk does is not shown here.
mswkNPC001 = "TALKFONT03/font00/I<36>"
mswkNPC025 = "TALKFONT03/font00/I<37>"
mswkNPC028 = "TALKFONT03/font00/I<38>"
-- Flag 501: the opening scene has been played. Only this script asks for it in this stage.
if be:FLGisOn(501) == 0 then
    -- Flag 508: the first death still brings an explanation. No script of this stage asks for it.
    be:FLGset(508, 1)
    if be:DMgetCount() == 0 then
        g_messPlayerNo = 0
        -- Hides the players' displays for the scene.
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 10)
        -- Puts two Digi-Elves (n_digilff 2 and 3) and n_digilfm 0 at their places for the opening scene; the last two
        -- are moved away again at its end.
        be:sd("MODELCTRL", "n_digilff", 2, "MOVETRANS", "V<60,10,-10>/V<0,117,0>", 5)
        be:sd("MODELCTRL", "n_digilff", 2, "SQ_WAIT02", 5)
        be:sd("MODELCTRL", "n_digilff", 3, "MOVETRANS", "V<63.12,10,-55.8>/V<0,78.8,0>", 5)
        be:sd("MODELCTRL", "n_digilfm", 0, "MOVETRANS", "V<69.11,10,-13.79>/V<0,-90,0>", 5)
        be:sd("MODELCTRL", "n_digilfm", 0, "SQ_WAIT02", 5)
        be:FLGset(501, 1)
        be:sd("PLAYER", nil, -1, "OFCTRL", 5)
        -- The scene's camera runs while the Digi-Elves take turns making talking gestures, without any text.
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "camsp0101")
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_TALK", 20)
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_WAIT02", 50)
        be:DMsetSD("MODELCTRL", "n_digilfm", 0, "SQ_TALK", 60)
        be:DMsetSD("MODELCTRL", "n_digilfm", 0, "SQ_WAIT02", 110)
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_TALK", 100)
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_WAIT02", 160)
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_TALK", 180)
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_WAIT02", 210)
        be:DMsetSD("MODELCTRL", "n_digilfm", 0, "SQ_TALK", 190)
        be:DMsetSD("MODELCTRL", "n_digilfm", 0, "SQ_WAIT02", 220)
        be:DMsetSD("MODELCTRL", "n_digilff", 3, "SQ_WALK")
        local local_0
        -- The players who take part appear one after another, 20 frames apart, the first after 180 frames.
        local offset = 180
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", offset)
                offset = offset + 20
            end
        end
        -- Waits until the camera's movement is over; then two of the Digi-Elves walk.
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_WALK02")
        be:DMsetSD("MODELCTRL", "n_digilfm", 0, "SQ_WALK03", 20)
        -- Waits first until the walk has begun, then until it has ended.
        be:DMchkSD("MODELCTRL", "n_digilff", 2, "ISSEQNAME", "SQ_WALK02", "==0")
        be:DMchkSD("MODELCTRL", "n_digilff", 2, "ISSEQNAME", "SQ_WALK02", "!=0")
        -- First part of the talk: she greets the new members of the Digital Security Guard (D.S.G.) and introduces
        -- the Digi-Elves.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk67051 = "TALKFONT02/font00/I<39>"
        funcOneMessage(mswk67051)
        mswk67052 = "TALKFONT02/font00/I<40>"
        funcOneMessage(mswk67052)
        mswk67053 = "TALKFONT02/font00/I<41>"
        funcOneMessage(mswk67053)
        funcCloseMessage("talk", "n_digilff", "デジルフ", 2, "demo")
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_TALK")
        -- Second part: after an error in the Home Server only the Call, Save and Bank Keepers work, and the gate to
        -- the other servers is closed.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk67054 = "TALKFONT02/font00/I<42>"
        funcOneMessage(mswk67054)
        mswk67055 = "TALKFONT02/font00/I<43>"
        funcOneMessage(mswk67055)
        mswk67056 = "TALKFONT02/font00/I<44>"
        funcOneMessage(mswk67056)
        mswk67057 = "TALKFONT02/font00/I<45>"
        funcOneMessage(mswk67057)
        mswk67058 = "TALKFONT02/font00/I<46>"
        funcOneMessage(mswk67058)
        funcCloseMessage("talk", "n_digilff", "デジルフ", 2, "demo")
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_TALK")
        -- Third part: she is worried, but trusts in the D.S.G.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk67059 = "TALKFONT02/font00/I<47>"
        funcOneMessage(mswk67059)
        mswk67060 = "TALKFONT02/font00/I<48>"
        funcOneMessage(mswk67060)
        funcCloseMessage("talk", "n_digilff", "デジルフ", 2, "demo")
        -- A beep announces the D.S.G. message. The Digi-Elf plays SQ_DELAY01 and the scene waits for its end; what
        -- the movement looks like is not known.
        be:DMsetSD("SOUND", nil, -1, "PLAY", "mlBEEP01")
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_DELAY01")
        be:DMchkSD("MODELCTRL", "n_digilff", 2, "ISSEQNAME", "SQ_DELAY01", "==0")
        be:DMchkSD("MODELCTRL", "n_digilff", 2, "ISSEQNAME", "SQ_DELAY01", "!=0")
        -- The message, in the window without a speaker: all members who just logged in are to report to Commander
        -- Ophanimon.
        funcOpenMessage("mess", "n_digilff", "デジルフ")
        mswk67061 = "TALKFONT01/font00/I<49>"
        funcOneMessage(mswk67061)
        mswk67062 = "TALKFONT01/font00/I<50>"
        funcOneMessage(mswk67062)
        funcCloseMessage("mess", "n_digilff", "デジルフ", 2, "demo")
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_TALK")
        -- Last part: she sends the players through the gate to the Commander Room.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk67063 = "TALKFONT02/font00/I<51>"
        funcOneMessage(mswk67063)
        mswk67064 = "TALKFONT02/font00/I<52>"
        funcOneMessage(mswk67064)
        mswk67065 = "TALKFONT02/font00/I<53>"
        funcOneMessage(mswk67065)
        funcCloseMessage("talk", "n_digilff", "デジルフ", 2, "demo")
        -- The scene is over: Digi-Elf 2 and Agumon begin to walk about, and the other two are put at new places in
        -- the lobby.
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "ONCTRL")
        be:DMsetSD("MODELCTRL", "n_digilff", 2, "SQ_WALKON")
        be:DMsetSD("MODELCTRL", "n_digilff", 3, "SQ_WAIT")
        be:DMsetSD("MODELCTRL", "n_digilff", 3, "MOVETRANS", "V<240,40,-150>/V<0,0,0>", 10)
        be:DMsetSD("MODELCTRL", "n_digilfm", 0, "SQ_WAIT")
        be:DMsetSD("MODELCTRL", "n_digilfm", 0, "MOVETRANS", "V<258.187,40,174>/V<0,180,0>", 10)
        be:DMsetSD("MODELCTRL", "n_agumon", 0, "SQ_WALKON", 14)
        -- After two seconds the displays, the usual camera, control of the models and the areas on the ground come
        -- back.
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 120)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 120)
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 120)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 120)
        be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", 120)
        be:DMsetSD("MATCTRL", nil, -1, "RESTART", 120)
        be:DMrun()
    end
else
    -- Later visits: the entrance decides how the players come in. 0 is the usual one, 3 the return gate, both with
    -- 'trans'; 1, 2 and 4 use 'stay'. Which doors those three are is not shown here.
    if be:PLAYERgetPos() == 0 then
        funcStageIn("trans")
    elseif be:PLAYERgetPos() == 1 then
        funcStageIn("stay")
    elseif be:PLAYERgetPos() == 2 then
        funcStageIn("stay")
    elseif be:PLAYERgetPos() == 3 then
        funcStageIn("trans")
    elseif be:PLAYERgetPos() == 4 then
        funcStageIn("stay")
    end
    -- Digi-Elf 2 and Agumon walk about the lobby from the start.
    be:sd("MODELCTRL", "n_digilff", 2, "SQ_WALKON", 25)
    be:sd("MODELCTRL", "n_agumon", 0, "SQ_WALKON", 14)
end
-- For every visit: the players' status, all prepared parts of the picture, the layers, and light again from dark.
funcPlayerStatusSet()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)
