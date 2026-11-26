# 808-M

808-M is MIDI CONTROLLED drum sampler with up to 8 voices.  808-M is designed to use the
same sample set that appears in its companion firmware, 808.  This includes an assortment of 8-bit 
u-Law TR-808, TR-909, DR-55, and LinnDrum drum samples, along with samples from the
Roland D-110 and the Kawai K4.  Samples can be set to be one-shot or looping.
808-M is meant to run on the AE Modular 
GRAINS, but it could be adapted to any Arduino.

SET GRAINS TO MOZZI MODE.  Sorry, no Grains mode.

You will need to install the Mozzi Library.  You can do this from the Library Manager
in your Arduino IDE.

To set up 808-M, you just have to do a few things:

- Get some samples.  808-M uses the same samples as those stored in the 808 firmware.  Go there
  to get the tr808, tr909, linn, dr55, k4, and d110 samples.  https://github.com/eclab/grains/tree/main/808
  Store them in the same location in 808-M as they appear in the 808 directory.

- State the sample files you're using.  If the sample file is ULaw (all the ones which
  come with 808 are U-Law) you need to state that; otherwise you need to state that it
  is linear.

- State which FORMAT you're using.  The FORMAT specifies how many samples they are and how they are used.

- You may also wish to indicate whether the sample is looping (only makes sense for FORMAT 0, 1, and 10).

FORMATS differ in capability based on the number of samples involved so as to maximize 
GRAINS's limited interface.  FORMAT\_1 has only one sample but lets you specify the start 
and end sample points, and the overall volume.  FORMAT\_2 has two samples but you can tune their 
pitch; you can also set overall volume.  FORMATs 3...8 have 3...8 samples, but only the first 
two can have their pitches tuned; you can also set overall volume.  FORMAT 10 has only
one sample but plays it as a chord.

Why have formats 2 through 8?  Why not just have FORMAT\_8?  There are a couple of reasons.
First, we'd like to be roughly compatible with 808, which must have multiple formats.  Second,
more voices means somewhat less total memory, so formats with fewer voices can have samples that
play a bit longer.  Third, fewer voices are likely to pop and glitch less. 

### About Pitch

Pitch is specified in different ways:

- FORMAT 1 and FORMAT 10 specify pitch according to your choice of MIDI note.
- FORMATs 1A, 2, 3, 4, 5, 6, 7, and 8 are meant for drums and let you tune the pitch manually (NOT volt/octave), 
  but you do not set it by MIDI. 
- FORMAT 0 does not let you set the pitch at all.  The sample is simply played as is.

Mozzi's sampler facility is very primitive, and changes in pitch 
will have a lot of aliasing and other artifacts.

### Differences with 808 Firmware

808-M is based on and quite similar to my 808 GRAINS firmware.  But since 808-M is triggered by
MIDI, there are some important differences:

- FORMATs 5A, 7A, and 9 are missing.  [5A and 7A are now redundant, and 9 samples can't be played simultaneously without overflowing the numerical range].
- FORMAT 3, 4, 5, 6, 7, and 8 no longer use pots to control which samples are triggered.
  Instead, the pots control the pitch tuning of the first two samples, and the overall volume.
- FORMATs 1 and 10 longer use a pot to control volt/octave pitch.  Instead, that pot is used for
  overall volume.
- There are some differences in trigger out. 
- At present FORMAT 10 DOES NOT WORK and is commented out.

### Drum Samples

808-M does not come with any samples, to save space on github.  Instead, look in 808's
sample library for both drum/one-shot samples and looping samples.

### Memory Allocation
I'm not yet sure what the maximum memory available for 808-M samples is, but it appears to be somewhat
more than the memory available for 808.  808 provides about 26000 bytes of memory for drum samples, 
but if you're using FORMAT\_1 or FORMAT\_10, you have about 20500 bytes total.   The total byte length 
of your samples cannot exceed that amount.

### Computational Power

As you increase the number of triggers (to say, 4 or 5), Mozzi will start to struggle
to keep up.  You might occasionally get a little click.  You can reduce the clicks by
reducing the CONTROL_RATE from 64 to something less, but the drum machine will start
to get sloppy in its response to triggers.  It's already really sloppy as it is: 64 means
that it checks for triggers only 64 times a second, or every 15 ms.

Small clicks also occur when the samples are too long and must be reset, especially on
top of one another.  I notice this with snare drums + bass drums together, running too
fast.

I have also noticed that occasionally one sample will start slightly before other
samples played at the same time.  I do not know if this is a Mozzi bug or a bug in the
TRIQ164 sequencer I'm using.  If most of your samples are played on different beats,
you will probably never even notice this.

### Channel

You can set 808-M's channel to 0...15 (for channels 1...16) or to OMNI (to listen to any of 
This is set with a #define in the code as shown.  By default it is OMNI.

### Poly Chaining

If you have more than one 808-M, you can set them to poly-chain the MIDI in order to play chords.
Let's say you had three 808-M GRAINS units called A, B, and C. You would:

1. Feed MIDI into A's DIGITAL OUT
2. Attach A's AUDIO IN to B's DIGITAL OUT
3. Attach B's AUDIO IN to C's DIGITAL OUT
4. Set up A to be POLY CHAINING
5. Set up B to be POLY CHAINING
6. Set up C to NOT POLY CHAIN [since it's the end of the chain]
7. Set up A, B, and C to receive the same CHANNEL, commonly (but not required to be) OMNI.

To set up 808-M to be POLY CHAINING, uncomment a #define as shown in the code.

Note that 808-M must use SoftSerial on the Arduino, which is slow.  It may miss incoming notes
if it is busy writing notes out to the next GRAINS module.  This won't be fixed until we have access
to hardware serial in GRAINS V2.


## Setting the Sample Files 

You set the sample files by setting up to 9 #define statements in the code to the filenames of the samples.   Each sample file is a ".h" file which has been converted from a WAV file using Mozzi's tools, and slightly tweaked so it can be loaded by 808 easily.  I provide a bunch of examples. 

You can load samples as **8-bit signed** or **8-bit u-Law**.  u-Law samples have a **much lower noise floor**, and I strongly urge you to use them instead.  All the samples in your GRAINS module must be one or the other format: you cannot mix them.  You specify which format as a #define in the code.

Is a sample too loud compared to the others?  You can adjust the relative gain of each sample by setting certain #defines in the code.

## Adjusting Individual Sample Volume

Is a sample too loud compared to the others?  
You can adjust the relative gain of each sample by reducing certain #defines in the code.
The values go between 0 (fully muted) to 8 (standard volume).  You can go higher but risk clipping.
NOTE: this feature is turned off for FORMAT\_5, because with 5 triggers, the computational
cost is just too high.  It is also turned off for FORMAT\_10.

NOTE 2: this feature is particularly useful for FORMAT\_1, which has a fixed volume.  For many sounds
you might get away with a slightly larger gain (perhaps 9? 10?) for GAIN\_0.

## Trigger Out

Whenever a sample begins playing, a trigger is raised out to TRIGGER OUT (IN3).  This may be useful in starting an envelope etc.

## Looping
You can set samples to loop forever rather than to be one-shot.  
This is done by uncommenting a #define in the code as described there.


## Setting the Format

There are many formats, and they dictate the number of samples used, how they're grouped, and how the interface is presented.   You set the format with a #define in the code.  Here is a summary of the formats:

- **FORMAT\_0** \
A single sample, triggered by any note (but no pitch), with no options, aiming for minimal noise and accurate triggering
- **FORMAT\_1** \
A single sample, triggered by any note (with pitch specified by MIDI), plus editable start/end points
- **FORMAT\_1A** \
A single sample, triggered by any note (with pitch specified by MIDI), with pitch control, plus total volume control
- **FORMAT\_2** \
A single sample, triggered by any note (with pitch specified by MIDI), with pitch control, plus total volume control
- **FORMAT\_3** \
Three samples, triggered with middle C, C#, D, the first two with pitch control, plus total volume control
- **FORMAT\_4** \
Four samples, triggered with middle C, C#, D, D#, the first two with pitch control, plus total volume control
- **FORMAT\_5** \
Five samples, triggered with middle C, C#, D, D#, E, the first two with pitch control, plus total volume control
- **FORMAT\_6** \
Six samples, triggered with middle C, C#, D, D#, E, F, the first two with pitch control, plus total volume control
- **FORMAT\_7** \
Seven samples, triggered with middle C, C#, D, D#, E, F, F#, the first two with pitch control, plus total volume control
- **FORMAT\_8** \
Eight samples, triggered with middle C, C#, D, D#, E, F, F#, G, the first two with pitch control, plus total volume control
- **FORMAT\_9** \
Nine samples, triggered with middle C, C#, D, D#, E, F, F#, G, G#, the first two with pitch control, plus total volume control
- **FORMAT\_10** \
A single sample, triggered by any note (with pitch specified by MIDI), but the sample produces a chord.  At present DOES NOT WORK.

## Configurations

Each format has a different configuration.  

### FORMAT\_0
In this format there is a single sample, SAMPLE\_1, triggered by any MIDI note.
There are no options: the goal is to reduce noise as much as possible.

    POT 3                UNUSED
    POT 2                UNUSED
    POT 1                UNUSED
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 UNUSED
    IN 1                 UNUSED

### FORMAT\_1
In this format there is a single sample, SAMPLE\_1, whose pitch is specified by the MIDI note.
You can change its start and end points with the pots, as well as overall volume.

    POT 3                END 1           [If START > END, they are swapped]      [Set to MAN]
    POT 2                START 1         [If START > END, they are swapped]      [Set to MAN]
    POT 1                VOLUME
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 UNUSED
    IN 1                 VOLUME CV

### FORMAT\_1A
In this format there is a single sample, SAMPLE\_1, triggered by any MIDI note.  
You can adjust its pitch and start and end points with the pots.

    POT 3                END	           	[If START > END, they are swapped]      [Set to MAN]
    POT 2                START         	[If START > END, they are swapped]      [Set to MAN]
    POT 1                PITCH         	[CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 UNUSED
    IN 1                 PITCH CV

### FORMAT\_2
There are two samples, SAMPLE\_1 and SAMPLE\_2,
triggered by MIDI notes starting at middle C.  You can change the pitch of each
one and the total volume with the pots.  Set the volume such that when the two 
samples play simultaneously you don't have pops or clipping.

    POT 3                VOLUME
    POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 PITCH CV 2
    IN 1                 PITCH CV 1 

### FORMAT\_3
There are three samples, SAMPLE\_1 through SAMPLE\_3,
triggered by MIDI notes starting at middle C.  You can change the pitch
of SAMPLE\_1 and SAMPLE\_2 with the pots, as well as the total volume.
Set the volume such that when the samples play
simultaneously you don't have pops or clipping.

    POT 3                VOLUME
    POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 PITCH CV 2
    IN 1                 PITCH CV 1 

### FORMAT\_4
There are four samples, SAMPLE\_1 through SAMPLE\_4. 
triggered by MIDI notes starting at middle C. You can change the pitch
of SAMPLE\_1 and SAMPLE\_2 with the pots, as well as the total volume.
Set the volume such that when the samples play
simultaneously you don't have pops or clipping.

    POT 3                VOLUME
    POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 PITCH CV 2
    IN 1                 PITCH CV 1 

### FORMAT\_5
There are five samples, SAMPLE\_1 through SAMPLE\_5,
triggered by MIDI notes starting at middle C.  You can change the pitch
of SAMPLE\_1 and SAMPLE\_2 with the pots, as well as the total volume.
Set the volume such that when the samples play
simultaneously you don't have pops or clipping.

    POT 3                VOLUME
    POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 PITCH CV 2
    IN 1                 PITCH CV 1 

### FORMAT\_6
There are six samples, SAMPLE\_1 through SAMPLE\_6,
triggered by MIDI notes starting at middle C.  You can change the pitch
of SAMPLE\_1 and SAMPLE\_2 with the pots, as well as the total volume.  
Set the volume such that when the samples play
simultaneously you don't have pops or clipping.

    POT 3                VOLUME
    POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 PITCH CV 2
    IN 1                 PITCH CV 1 

### FORMAT\_7
There are seven samples, SAMPLE\_1 through SAMPLE\_7,
triggered by MIDI notes starting at middle C.  You can change the pitch
of SAMPLE\_1 and SAMPLE\_2 with the pots, as well as the total volume.
Set the volume such that when the samples play
simultaneously you don't have pops or clipping.

    POT 3                VOLUME
    POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 PITCH CV 2
    IN 1                 PITCH CV 1 

### FORMAT\_8
There are eight samples, SAMPLE\_1 through SAMPLE\_8,
triggered by MIDI notes starting at middle C.  You can change the pitch
of SAMPLE\_1 and SAMPLE\_2 with the pots, as well as the total volume.
Set the volume such that when the samples play
simultaneously you don't have pops or clipping.

    POT 3                VOLUME
    POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 PITCH CV 2
    IN 1                 PITCH CV 1 

### FORMAT\_10
NOTE: AT PRESENT FORMAT 10 HAS A BUG AND DOES NOT WORK.  Don't use it.  It is commented out.

In this format there is a single sample, SAMPLE\_1, but it is played
as a chord.  The pitch is specified by the MIDI note.  You can change the chord type 
and overall volume.  Note that the samples in the
chord will be different lengths -- you'll need to make sure you envelope them.
When the longest (lowest) sample has finished playing, the OUTPUT TRIGGER will be set.

    POT 3                CHORD CHOICE
    POT 2                VOLUME
    POT 1                UNUSED
    GATE OUT             MIDI IN
    AUDIO IN             OPTIONAL POLYCHAIN OUT
    IN 3                 TRIGGER OUT
    IN 2                 VOLUME CV
    IN 1                 UNUSED
    
#### Chords

The chords are, in order:

- No Chord (one note, but perhaps FORMAT\_1 would be a better option, cleaner and with more memory)
- Intervals: minor 3, Major 3, 4, 5, minor 6, Major 6, minor 7, octave, octave + minor 3, octave + major 3, octave + 5
- Triads: minor, minor first inversion, minor second inversion, Major, Major first inversion, Major second inversion
- Sevenths: 7, minor 7, Major 7, diminished 7
- Octave Triads: minor + octave, Major + octave  

