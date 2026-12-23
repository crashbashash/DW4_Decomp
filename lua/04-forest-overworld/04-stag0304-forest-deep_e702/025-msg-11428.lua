-- n_recorder_00.lua
-- Plays the recorder's message, Chief Leomon's Exploration Report No. 019: the building's entrance is near but
-- security is tight, then the speaker meets Luce and his group is attacked. Four pages, each waiting for a button.
-- hit_n_recorder.lua runs it when a player hits the recorder to talk to it.
if 1 == 1 then
    if 1 == 1 then
        -- "mess" is the plain window without a speaker's picture and name.
        funcOpenMessage("mess", "n_recorder")
        mswk11428 = "TALKFONT01/font00/I<11>"
        funcOneMessage(mswk11428)
        mswk11429 = "TALKFONT01/font00/I<12>"
        funcOneMessage(mswk11429)
        mswk11430 = "TALKFONT01/font00/I<13>"
        funcOneMessage(mswk11430)
        mswk11431 = "TALKFONT01/font00/I<14>"
        funcOneMessage(mswk11431)
        -- Closing it also brings the displays back and lets players and enemies move again.
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        -- Never reached, as both conditions are always true: the developers' warning about a gap in the talk's
        -- branches.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
