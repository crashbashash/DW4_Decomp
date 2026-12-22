#!/usr/bin/env python3
"""tools/reflectedclasses.py reads a class from its header: the comment above it ends with its size."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import reflectedclasses  # noqa: E402

BODY = "class %s : public igObject {\npublic:\n    int _count;    /* +8 how many */\n};\n"


class TheCommentAboveAClass(unittest.TestCase):
    def load(self, text):
        root = self.enterContext(tempfile.TemporaryDirectory())
        path = os.path.join(root, "igFoo.h")
        with open(path, "w") as out:
            out.write(text)
        return reflectedclasses.load(path, root)

    def test_the_size_alone_and_after_a_sentence(self):
        for comment in ("/* 12 bytes */", "/* 12 bytes. */", "/* Counts 16 things. 12 bytes. */",
                        "/* Counts the things that\n * 24 bytes hold. 12 bytes. */"):
            with self.subTest(comment):
                classes = self.load(comment + "\n" + BODY % "igFoo")
                self.assertEqual(classes["igFoo"].size, 12)
                self.assertEqual([f.name for f in classes["igFoo"].fields], ["_count"])
                self.assertEqual(classes["igFoo"].line, comment.count("\n") + 2)

    def test_a_comment_without_a_size_or_one_further_up_declares_no_registered_class(self):
        for text in ("/* Counts things. */\n", "/* 12 bytes. */\n\n", "/* 12 bytes. */\n/* Counts things. */\n",
                     "/* Things of 12 bytes. They are counted. */\n"):
            with self.subTest(text):
                self.assertEqual(self.load(text + BODY % "igFoo"), {})

    def test_each_class_of_a_header_has_its_own_comment(self):
        classes = self.load("/* One. 12 bytes. */\n" + BODY % "igFoo" + "\n/* 16 bytes */\n" + BODY % "igBar")
        self.assertEqual({name: cls.size for name, cls in classes.items()}, {"igFoo": 12, "igBar": 16})


if __name__ == "__main__":
    unittest.main()
