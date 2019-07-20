OSAL / Embedded System
--------------------------------------------------------------------------------

OSAL is an operating system abstraction layer. It provides an API to develop
portable, platform independent code with a particular application in embedded
systems.

This directory contains an example application setup in an OSAL environment.  A
minimalist OSAL library is contained in this directory, so that the system is
compiled in a realistic setup.

FILES: 
    main.c      -- implements the startup procedure (tasks, muteces, queues).
    tasks.c     -- tasks: lexical analyzer, receiver, and a system monitor.
    auxiliary.c -- auxiliary helper functions.

LICENSE/COPYRIGHT:

    Non-OSAL files in this directory (C) Frank-Rene Schaefer; License: MIT.
    
    OSAL is distributed under license terms named 'NASA Open Source Agreement
    Version 1.3'. It was originally developed by the Flight Software Systems
    Branch at NASA Goddard Space Flight Center.
--------------------------------------------------------------------------------
