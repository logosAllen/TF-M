Release Cadence and Process
===========================

Project Release Cadence
-----------------------

The project currently aims to do a release once every 4 months which will be
tagged on the master branch. There will be a code freeze (stop merging
non-essential changes) up to 3 weeks prior to the target release date. The
release candidates will start appearing after this and only bug fixes or
updates required for the release will be merged. The maintainers are free
to use their judgement on what changes are essential for the release.

The release testing will be performed on release candidates and depending on
issues found, additional release candidates may be created to fix the issues.

::

                             |<------------4 months----------->|
          |<--upto 3 weeks-->|              |<--upto 3 weeks-->|
    +----------------------------------------------------- ----------> time
          |                  |              |                  |
        code freeze        ver w.x        code freeze        ver y.z

Although this document specifies the release cadence, this does not preclude
an adhoc release for specific project requirements.

Process for Platform Removal
----------------------------

A platform may need to be removed from upstream code due to lack of community
interest or it may have reached end of life. The below section calls out the
process for removing platform support from TF-M.

1. An email to the TF-M mailing list proposing the removal of the platform.

2. The merit of the proposal will be considered by the maintainers for a
period of 4 weeks and community can express their opinion on the same during
this time window. The platform owner can veto the proposal and incase of
multiple platform owners with differing opinion or community having interest
in the platform, then the project maintainer can work with the platform owner
and use their discretion to decide on the proposal.

3. Once a decision is made to remove the platform, the platform is considered
to be in `deprecated` state as per platform support lifecyle defined here:
"https://developer.trustedfirmware.org/w/collaboration/project-maintenance-process/".
The platform will be marked as deprecated and the TF-M version after which it
will be removed will also be mentioned. Suitable build time or runtime messages
needs to be incorporated to the platform to warn about the `deprecation`.

4. The project should strive to keep the `deprecated` platforms building/running
till the removal. This relies on platform owners being still actively involved
with the project and maintaining the platform.

5. Although this will be the usual process for platform deprecation and
eventual removal, the process still leaves room for the platform deprecation
to be cancelled after it has been marked as `deprecated` due to evolving project
and market requirements. This is left to consensus between project maintainers
and platform owner/s.

6. Once a platform has been removed, it can be added back in future and
this would follow the same guidelines as for a new platform contribution.

The below list calls out platforms marked for deprecation according to the
above process and the platform will be removed soon after the mentioned
release.

+--------------------------------+---------+-----------------------------------+
|    Deprecated Platform         | Removed | Comments                          |
|                                | after   |                                   |
|                                | Release |                                   |
+================================+=========+===================================+
|                                |         |                                   |
+--------------------------------+---------+-----------------------------------+

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
