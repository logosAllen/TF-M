########################
Documentation generation
########################

The build system is prepared to support generation of two documents:
The Reference Manual and the User Guide.
The Reference Manual is Doxygen based, while the User Guide is
Sphinx based. Both documents can be generated in HTML and PDF format.

Support for document generation in the build environment is not mandatory.
Missing document generation tools will not block building the TF-M firmware.

************************************
To compile the TF-M Reference Manual
************************************

The following additional tools are needed:

    - Doxygen v1.8.0 or later
    - Graphviz dot v2.38.0 or later
    - PlantUML v1.2018.11 or later
    - Java runtime environment 1.8 or later (for running PlantUML)
    - LaTeX - for PDF generation only
    - PdfLaTeX - for PDF generation only

.. tabs::

    .. group-tab:: Linux

        Set-up the needed tools and environment

        .. code-block:: bash

            sudo apt-get install -y doxygen graphviz default-jre
            mkdir ~/plantuml
            curl -L http://sourceforge.net/projects/plantuml/files/plantuml.jar/download --output ~/plantuml/plantuml.jar
            export PLANTUML_JAR_PATH=~/plantuml/plantuml.jar

        For PDF generation:

        .. code-block:: bash

            sudo apt-get install -y doxygen-latex

    .. group-tab:: Windows

        Download and install the following tools:

        - `Doxygen 1.8.8 <https://sourceforge.net/projects/doxygen/files/snapshots/doxygen-1.8-svn/windows/doxygenw20140924_1_8_8.zip/download>`__
        - `Graphviz 2.38 <https://graphviz.gitlab.io/_pages/Download/windows/graphviz-2.38.msi>`__
        - The Java runtime is part of the Arm DS installation or can be
          downloaded from `here <https://www.java.com/en/download/>`__
        - `PlantUML <http://sourceforge.net/projects/plantuml/files/plantuml.jar/download>`__
        -  `MikTeX <https://miktex.org/download>`__ - for PDF generation only

        Set the environment variables, assuming that:

        - doxygen, dot, and MikTeX binaries are available on the PATH.
        - Java JVM is used from Arm DS installation.

        .. code-block:: bash

            set PLANTUML_JAR_PATH=<plantuml_Path>\plantuml.jar
            set PATH=$PATH;<ARM_DS_PATH>\sw\java\bin

******************************
To compile the TF-M User Guide
******************************

The following additional tools are needed:

    - Python3 and the following modules:
    - Sphinx v1.7.9
    - m2r v0.2.0
    - sphinxcontrib-plantuml
    - sphinxcontrib-svg2pdfconverter
    - sphinx-rtd-theme
    - Graphviz dot v2.38.0 or later
    - PlantUML v1.2018.11 or later
    - Java runtime environment 1.8 or later (for running PlantUML)
    - LaTeX - for PDF generation only
    - PdfLaTeX - for PDF generation only

.. tabs::

    .. group-tab:: Linux

        Set-up the tools and environment

        .. code-block:: bash

            sudo apt-get install -y python3 graphviz default-jre
            pip install -r tools/requirements.txt
            mkdir ~/plantuml
            curl -L http://sourceforge.net/projects/plantuml/files/plantuml.jar/download --output ~/plantuml/plantuml.jar

        For PDF generation:

        .. code-block:: bash

            sudo apt-get install -y doxygen-latex
            export PLANTUML_JAR_PATH=~/plantuml/plantuml.jar

    .. group-tab:: Windows

        Download and install the following tools:

        - `Graphviz 2.38 <https://graphviz.gitlab.io/_pages/Download/windows/graphviz-2.38.msi>`__
        - The Java runtime is part of the Arm DS installation or can be `downloaded from here <https://www.java.com/en/download/>`__
        - `PlantUML <http://sourceforge.net/projects/plantuml/files/plantuml.jar/download>`__
        - `MikTeX <https://miktex.org/download>`__ - for PDF generation only
        - Python3 `(native Windows version) <https://www.python.org/downloads/>`__
        - The necessary Python3 packages are listed in the requirements.txt file.

        To install all needed packages just do:

        .. code-block:: bash

            pip install -r tools\requirements.txt

        .. Note::
            When building the documentation the first time, MikTeX might prompt
            for installing missing LaTeX components. Please allow the MikTeX
            package manager to set-up these.

        Set the environment variables, assuming that:

        - plantuml.jar is available at c:\\plantuml\\plantuml.jar
        - doxygen, dot, and MikTeX binaries are available on the PATH.
        - Java JVM is used from DS5 installation.

        .. code-block:: bash

            set PLANTUML_JAR_PATH=<plantuml_Path>\plantuml.jar
            set PATH=$PATH;<ARM_DS_PATH>\sw\java\bin

--------------

*Copyright (c) 2017-2021, Arm Limited. All rights reserved.*
