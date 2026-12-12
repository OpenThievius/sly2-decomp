# SPDX-License-Identifier: GPL-3.0-or-later
"""Puts the script folders on sys.path so the tests import the tools as modules (scripts/ is not a package). Imported first by every
test file; scripts/build comes first, then scripts/, scripts/matching and scripts/vu, as the tools find each other."""
import os
import sys

SCRIPTS = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'scripts')
sys.path[:0] = [SCRIPTS, os.path.join(SCRIPTS, 'build'), os.path.join(SCRIPTS, 'matching'), os.path.join(SCRIPTS, 'vu')]
sys.path.insert(0, os.path.join(SCRIPTS, 'build'))
