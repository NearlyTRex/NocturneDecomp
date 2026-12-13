# Local imports
import check_authentic_flags

# The authenticity toggles as they are, not as a fixture has them: every toggle
# gated somewhere, documented in its header block and in
# docs/authenticity-flags.md, and the counts that doc and docs/releasing.md give
# in step with the header. check_authentic_flags.py is the linter; this runs it
# on the tree so a flag added without the rest fails the suite.


def test_the_authenticity_toggles_are_in_step_with_the_code_and_the_docs(capsys):
    code = check_authentic_flags.main()
    out = capsys.readouterr().out
    assert code == 0, out
