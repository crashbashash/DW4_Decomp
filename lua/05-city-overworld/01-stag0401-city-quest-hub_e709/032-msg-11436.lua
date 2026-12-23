-- n_recorder_01.lua
-- Talk of the second recorder (n_recorder, copy 1), started when a player hits it: a report left by Chief Leomon in
-- three pages, about the new Compiler Ship, which flies to the next area but needs two new ID Passes. It depends on
-- no story flag.

-- Both checks are always true, so the talk is the same each time.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11436 = "TALKFONT01/font00/I<35>"
        funcOneMessage(mswk11436)
        mswk11437 = "TALKFONT01/font00/I<36>"
        funcOneMessage(mswk11437)
        mswk11438 = "TALKFONT01/font00/I<37>"
        funcOneMessage(mswk11438)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        -- Never reached. The developers' own warning, in Japanese: debug, there is a gap in the control of the
        -- conversation.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
