# jbig85

Copyright (c) 1995 Markus Kuhn<br>
Arduino library and examples by Larry Bank<br>
bitbank@pobox.com<br>

## What is it?

An 'embedded-friendly' JBIG1 encoder and decoder. JBIG1 is an efficient 1-bit image compression scheme built around an arithmetic statistical coder. It can compress most images smaller than both CCITT Group4 and PNG. The JBIG specification (ITU T.82) contains a long list of features that are not practical or possible on constrained systems, so a subset was defined (ITU T.85). This narrower set of options requires very little RAM (typically less than 6K) and is the purpose of this library. 

## Why did you write it?

I have worked with bitonal imaging since 1989 and have been fascinated with efficient ways of comprssing and displaying these images. JBIG is a very clever compression scheme that may have missed its moment in history because it conflicted with a patent by IBM. That patent has long expired and JBIG can be useful for storing and transmitting 1-bit images in fewer bytes than other compression methods.

Markus' original text files are part of this repo:<br>
ANNOUNCE<br>
LICENSE.txt (originally named COPYING)<br>
CHANGES<br>
INSTALL<br>
TODO<br>

