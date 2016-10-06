Install     {#pageInstall}
=======

Windows
-------

The provided software archive contains all the necessary dependencies

Linux
-----

On linux we rely on the distribution package management system. To run the PIPER application, the required packages are:

      python2.7, python-numpy, libxml2-utils, freeglut3

Some functionnalities rely on octave scripts and a few octave toolboxes, to be able to use them, install the additionnal packages:

      octave, liboctave-dev, unzip

And then install the octave packages, start octave and proceed with:

      octave:1> pkg install -forge io
      octave:2> pkg install -forge statistics