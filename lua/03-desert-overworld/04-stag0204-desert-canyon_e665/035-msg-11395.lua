-- n_recorder_00.lua
-- Plays the message of the first recorder (n_recorder) in the desert canyon: four pages in a message window, one
-- after the other.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11395 = "TALKFONT01/font00/I<11>"
        funcOneMessage(mswk11395)
        mswk11396 = "TALKFONT01/font00/I<12>"
        funcOneMessage(mswk11396)
        mswk11397 = "TALKFONT01/font00/I<13>"
        funcOneMessage(mswk11397)
        mswk11398 = "TALKFONT01/font00/I<14>"
        funcOneMessage(mswk11398)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
