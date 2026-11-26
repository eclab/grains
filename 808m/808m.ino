// Copyright 2026 Sean Luke
// (sean@cs.gmu.edu)
//
// Released under the Apache 2.0 License
//
// Each of the Drum ".h" files is under Mozzi's license.


/// 808-M
///
/// 808-M is MIDI CONTROLLED a drum sampler with up to 9 voices.  808-M is designed to use the
/// same sample set that appears in its companion firmware, 808.  This includes an assortment of 8-bit 
/// u-Law TR-808, TR-909, DR-55, and LinnDrum drum samples, along with samples from the
/// Roland D-110 and the Kawai K4.  Samples can be set to be one-shot or looping.
/// 808-M is meant to run on the AE Modular 
/// GRAINS, but it could be adapted to any Arduino.
///
/// SET GRAINS TO MOZZI MODE.  Sorry, no Grains mode.
///
/// You will need to install the Mozzi Library.  You can do this from the Library Manager
/// in your Arduino IDE.
///
/// To set up 808-M, you just have to do a few things:
///
/// - Get some samples.  808-M uses the same samples as those stored in the 808 firmware.  Go there
///   to get the tr808, tr909, linn, dr55, k4, and d110 samples.  https://github.com/eclab/grains/tree/main/808
///   Store them in the same location in 808-M as they appear in the 808 directory.
///
/// - State the sample files you're using.  If the sample file is ULaw (all the ones which
///   come with 808 are U-Law) you need to state that; otherwise you need to state that it
///   is linear.
///
/// - State which FORMAT you're using.  The FORMAT is the layout of the 808's interface.
///   There are many formats available, and they dictate both how many samples will be used
///   which will be grouped to the same trigger (you can only play one sample from a group
///   on a given trigger at a given time).
///
/// - You may also wish to indicate whether the sample is looping (only makes sense for FORMAT 0, 1, and 10).
///
/// FORMATS differ in capability based on the number of samples involved so as to maximize 
/// GRAINS's limited interface.  FORMAT_1 has only one sample but lets you specify the start 
/// and end sample points, and the overall volume.  FORMAT_2 has two samples but you can tune their 
/// pitch; you can also set overall volume.  FORMATs 3...8 have 3...8 samples, but only the first 
/// two can have their pitches tuned; you can also set overall volume.  FORMAT 10 has only
/// one sample but plays it as a chord.
///
/// ABOUT PITCH
/// Pitch is specified in different ways:
/// - FORMAT 1 and FORMAT 10 specify pitch according to your choice of MIDI note.
/// - FORMATs 2...8 are meant for drums and let you tune the pitch manually (NOT volt/octave), 
///   but you do not set it by MIDI. 
/// - FORMAT 0 does not let you set the pitch at all.  The sample is simply played as is.
/// 
/// Mozzi's sampler facility is very primitive, and changes in pitch 
/// will have a lot of aliasing and other artifacts.
///
/// DIFFERENCES WITH 808 FIRMWARE
/// 808-M is based on and quite similar to my 808 GRAINS firmware.  But since 808-M is triggered by
/// MIDI, there are some important differences:
/// - FORMATs 5A, 7A, and 9 are missing.
/// - FORMAT 3, 4, 5, 6, 7, and 8 no longer use pots to control which samples are triggered.
///   Instead, the pots control the pitch tuning of the first two samples, and the overall volume.
/// - FORMATs 1 and 10 longer use a pot to control volt/octave pitch.  Instead, that pot is used for
///   overall volume.
/// - At present there is no TRIGGER OUT.  I may fix that in future releases. 
/// - At present, FORMAT_10 does not work and is commented out.
///
/// DRUM SAMPLES
/// 808-M does not come with any samples, to save space on github.  Instead, look in 808's
/// sample library for both drum/one-shot samples and looping samples.
///
/// MEMORY ALLOCATION
/// I'm not yet sure what the maximum memory available for 808-M samples is, but it appears to be somewhat
/// more than the memory available for 808.  808 provides about 26000 bytes of memory for drum samples, 
/// but if you're using FORMAT_1 or FORMAT_10, you have about 20500 bytes total.   The total byte length 
/// of your samples cannot exceed that amount.
///
///
/// COMPUTATIONAL POWER
/// As you increase the number of triggers (to say, 4 or 5), Mozzi will start to struggle
/// to keep up.  You might occasionally get a little click.  You can reduce the clicks by
/// reducing the CONTROL_RATE from 64 to something less, but the drum machine will start
/// to get sloppy in its response to triggers.  It's already really sloppy as it is: 64 means
/// that it checks for triggers only 64 times a second, or every 15 ms.
///
/// Small clicks also occur when the samples are too long and must be reset, especially on
/// top of one another.  I notice this with snare drums + bass drums together, running too
/// fast.
///
/// I have also noticed that occasionally one sample will start slightly before other
/// samples played at the same time.  I do not know if this is a Mozzi bug or a bug in the
/// TRIQ164 sequencer I'm using.  If most of your samples are played on different beats,
/// you will probably never even notice this.
///
/// CHANNEL
///
/// You can set 808-M's channel to 0...15 (for channels 1...16) or to OMNI (to listen to any of them).
/// This is set here:

// Set this to 0...15, or to OMNI
#define CHANNEL OMNI

/// POLY CHAINING
///
/// If you have more than one 808-M, you can set them to poly-chain the MIDI in order to play chords.
/// Let's say you had three 808-M GRAINS units called A, B, and C. You would:
///
/// 1. Feed MIDI into A's DIGITAL OUT
/// 2. Attach A's AUDIO IN to B's DIGITAL OUT
/// 3. Attach B's AUDIO IN to C's DIGITAL OUT
/// 4. Set up A to be POLY CHAINING
/// 5. Set up B to be POLY CHAINING
/// 6. Set up C to NOT POLY CHAIN [since it's the end of the chain]
/// 7. Set up A, B, and C to receive the same CHANNEL, commonly (but not required to be) OMNI.

/// To set up 808-M to be POLY CHAINING, just uncomment (remove the // before) the following line:

//#define POLY_CHAINING

/// Note that 808-M must use SoftSerial on the Arduino, which is slow.  It may miss incoming notes
/// if it is busy writing notes out to the next GRAINS module.  This won't be fixed until we have access
/// to hardware serial in GRAINS V2.

///
/// SETTING THE SAMPLE FILES
/// Each sample file is a ".h" file which has been converted from a WAV file using Mozzi's
/// tools, and slightly tweaked so it can be loaded by 808 easily.  I provide a bunch of
/// examples.  I also provide 9 files called "blank1.h" through "blank9.h".  If you do not
/// have 9 samples to load, fill the remaining slots with one each of these "blank" files.
/// It doesn't matter which ones you use as long as each slot has a diffrent one.  
/// ALL 9 SLOTS must have unique files.
/// 
// The default, which you can change, has 6 drum samples and three blank samples.
// That takes up 89% of memory.  If you want more samples, they have to be SHORT.

#define SAMPLE_1        "blank1.h"    // "k4/airvoice.h" // "d110/BreathChorLoop.h" // "k4/airvoicehi.h"   // "tr808/CL.h"    // "k4/airvoicehi.h"  // "d110/BreathChorLoop.h"             
#define SAMPLE_2        "blank2.h"
#define SAMPLE_3        "blank3.h"             
#define SAMPLE_4        "blank5.h"
#define SAMPLE_5        "blank4.h"
#define SAMPLE_6        "blank6.h"
#define SAMPLE_7        "blank7.h"          
#define SAMPLE_8        "blank8.h"


/*
#define SAMPLE_1        "tr808/CL.h"             
#define SAMPLE_2        "linn/congal.h"
#define SAMPLE_3        "linn/conga.h"             
#define SAMPLE_4        "linn/congah.h"
#define SAMPLE_5        "linn/congahh.h"
#define SAMPLE_6        "blank6.h"
#define SAMPLE_7        "blank7.h"          
#define SAMPLE_8        "blank8.h"
*/

/*
#define SAMPLE_1        "tr808/BD5000.h"             
#define SAMPLE_2        "tr808/CP.h"
#define SAMPLE_3        "tr808/RS.h"             
#define SAMPLE_4        "tr808/CH.h"
#define SAMPLE_5        "tr808/OH00.h"
#define SAMPLE_6        "tr808/SD1050.h"
#define SAMPLE_7        "tr808/HC00.h"          
#define SAMPLE_8        "tr808/CB.h"
*/

/*
             #define SAMPLE_1        "blank1.h"
             #define SAMPLE_2        "blank2.h"
             #define SAMPLE_3        "blank3.h"
             #define SAMPLE_4        "blank4.h"
             #define SAMPLE_5        "blank5.h"
             #define SAMPLE_6        "blank6.h"
             #define SAMPLE_7        "blank7.h"
             #define SAMPLE_8        "blank8.h"
*/

/// Here is an example with all empty samples, showing use of all the "blank" files.
/// You probably don't want this!  :-)

///             #define SAMPLE_1        "blank1.h"
///             #define SAMPLE_2        "blank2.h"
///             #define SAMPLE_3        "blank3.h"
///             #define SAMPLE_4        "blank4.h"
///             #define SAMPLE_5        "blank5.h"
///             #define SAMPLE_6        "blank6.h"
///             #define SAMPLE_7        "blank7.h"
///             #define SAMPLE_8        "blank8.h"


/// U-LAW SAMPLES
///
/// Your samples can be ALL 8-bit linear, or they can ALL be 8-bit uLaw.  uLaw sounds a lot better.
/// The samples in the tr808 directory are a
/// If they are
/// uLaw, you need to uncomment the following #define, that is, remove the //

#define USE_ULAW

// Note that when using U-Law, 808 will make the samples sound louder, so you'll need
// to turn the volume pot down.  The U-Law code also very slightly reduces the available
// memory for your samples in GRAINS.


/// LOOPING
///
/// You can set samples to loop forever rather than to be one-shot.  However only Formats
/// 0, 1, and 10 will turn the samples OFF when you do a NOTE OFF, so these are the only
/// ones that make sense to have looping.
/// This is done by uncommenting the following #define:

#define LOOPING



/// ADJUSTING INDIVIDUAL SAMPLE VOLUME
///
/// Is a sample too loud compared to the others?  
/// You can adjust the relative gain of each sample by reducing any of the following values.
/// The values go between 0 (fully muted) to 8 (standard volume).  You can go higher but risk clipping.
/// NOTE: this feature is turned off for FORMAT_10.
///
/// NOTE 2: this feature is particularly useful for FORMAT_1, which has a fixed volume.  For many sounds
/// you might get away with a slightly larger gain (perhaps 9? 10?) for GAIN_0.

#define GAIN_0          8
#define GAIN_1          8
#define GAIN_2          8
#define GAIN_3          8
#define GAIN_4          8
#define GAIN_5          8
#define GAIN_6          8
#define GAIN_7          8
#define GAIN_8          8
#define GAIN_9          8


/// SETTING THE FORMAT
/// There are 11 formats, and they dictate the number of samples used, how they're
/// grouped, and how the interface is presented.   Here are the format names, don't
/// play with this:

#define FORMAT_0        0               // A single sample, triggered by any note (but no pitch), with no options, aiming for minimal noise and accurate triggering
#define FORMAT_1        1               // A single sample, triggered by any note (with pitch specified by MIDI), plus editable start/end points
#define FORMAT_1A       2               // A single sample, triggered by any note (with pitch specified by MIDI), with pitch control, plus total volume control
#define FORMAT_2        3               // Two samples, triggered with middle C and C#, each with pitch control, plus total volume control
#define FORMAT_3        4               // Three samples, triggered with middle C, C#, D, the first two with pitch control, plus total volume control
#define FORMAT_4        5               // Four samples, triggered with middle C, C#, D, D#, the first two with pitch control, plus total volume control
#define FORMAT_5        6               // Five samples, triggered with middle C, C#, D, D#, E, the first two with pitch control, plus total volume control
#define FORMAT_6        8               // Six samples, triggered with middle C, C#, D, D#, E, F, the first two with pitch control, plus total volume control
#define FORMAT_7        9               // Seven samples, triggered with middle C, C#, D, D#, E, F, F#, the first two with pitch control, plus total volume control
#define FORMAT_8        11              // Eight samples, triggered with middle C, C#, D, D#, E, F, F#, G, the first two with pitch control, plus total volume control
// Presently doesn't work right
//#define FORMAT_10       13              // A single sample, triggered by any note (with pitch specified by MIDI), but the sample produces a chord

/// You set the format by changing the following value.  For example, to set to FORMAT_7,
/// you would change below to   #define FORMAT FORMAT_7

#define FORMAT FORMAT_1


/// The CONTROL_RATE value below indicates how often per second Mozzi checks for incoming
/// triggers and changes to knobs.  You want this as large as possible, so Mozzi checks for
/// triggers a lot and so its drumming is tight.  Low values are very sloppy.  But higher 
/// values also means Mozzi's audio engine will struggle to keep up.  This has two impacts:
///
/// 1. You'll hear a background hum related to output sound generator.  The pitch of the 
///    hum is directly related to the control rate, and is particularly high (well, mid-level)
///    especially for the formats with more samples (7, 8, 9, etc.)  It's fairly low and 
///    ina around 100 (but 100 is pretty sloppy).
///
/// 2. Higher values and you'll start getting pops and crackles here and there as Mozzi can't
///    keep the audio going.
///
/// A value of 256 seems to be pretty good except for and 7, which can't handle that
/// speed.  I keep them down to 128.  But you might drop down into the sloppy range (64 to 128)
/// if it bothers you.

#if ((FORMAT == FORMAT_7) || (FORMAT == FORMAT_10))
#define CONTROL_RATE 128					// this used to be 200 but Mozzi 2.0.1 forbids it. 
#else
#define CONTROL_RATE 256					// this used to be 200 but Mozzi 2.0.1 forbids it. 
#endif


/// THE FORMATS, and their associated CONFIGURATIONS, are described in detail below:

/// FORMAT_0
/// In this format there is a single sample, SAMPLE_1, triggered by any MIDI note.
/// There are no options: the goal is to reduce noise as much as possible.
// POT 3                UNUSED
// POT 2                UNUSED
// POT 1                UNUSED
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 UNUSED
// IN 1                 UNUSED

/// FORMAT_1
/// In this format there is a single sample, SAMPLE_1, whose pitch is specified by the MIDI note.
/// You can change its start and end points with the pots, as well as overall volume.
// POT 3                END 1           [If START > END, they are swapped]      [Set to MAN]
// POT 2                START 1         [If START > END, they are swapped]      [Set to MAN]
// POT 1                VOLUME
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 UNUSED
// IN 1                 VOLUME CV

/// FORMAT_1A
/// In this format there is a single sample, SAMPLE_1, triggered by any MIDI note.  
/// You can adjust its pitch and start and end points with the pots.
// POT 3                END	           	[If START > END, they are swapped]      [Set to MAN]
// POT 2                START         	[If START > END, they are swapped]      [Set to MAN]
// POT 1                PITCH         	[CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 UNUSED
// IN 1                 PITCH CV

/// FORMAT_2
/// There are two samples, SAMPLE_1 and SAMPLE_2,
/// triggered by MIDI notes starting at middle C.  You can change the pitch of each
/// one and the total volume with the pots.  Set the volume such that when the two 
/// samples play simultaneously you don't have pops or clipping.
// POT 3                VOLUME
// POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 PITCH CV 2
// IN 1                 PITCH CV 1 

/// FORMAT_3
/// There are three samples, SAMPLE_1 through SAMPLE_3,
/// triggered by MIDI notes starting at middle C.  You can change the pitch
/// of SAMPLE_1 and SAMPLE_2 with the pots, as well as the total volume.
/// Set the volume such that when the samples play
/// simultaneously you don't have pops or clipping.
// POT 3                VOLUME
// POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 PITCH CV 2
// IN 1                 PITCH CV 1 

/// FORMAT_4
/// There are four samples, SAMPLE_1 through SAMPLE_4. 
/// triggered by MIDI notes starting at middle C. You can change the pitch
/// of SAMPLE_1 and SAMPLE_2 with the pots, as well as the total volume.
/// Set the volume such that when the samples play
/// simultaneously you don't have pops or clipping.
// POT 3                VOLUME
// POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 PITCH CV 2
// IN 1                 PITCH CV 1 

/// FORMAT_5
/// There are five samples, SAMPLE_1 through SAMPLE_5,
/// triggered by MIDI notes starting at middle C.  You can change the pitch
/// of SAMPLE_1 and SAMPLE_2 with the pots, as well as the total volume.
/// Set the volume such that when the samples play
/// simultaneously you don't have pops or clipping.
// POT 3                VOLUME
// POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 PITCH CV 2
// IN 1                 PITCH CV 1 

/// FORMAT_6
/// There are six samples, SAMPLE_1 through SAMPLE_6,
/// triggered by MIDI notes starting at middle C.  You can change the pitch
/// of SAMPLE_1 and SAMPLE_2 with the pots, as well as the total volume.  
/// Set the volume such that when the samples play
/// simultaneously you don't have pops or clipping.
// POT 3                VOLUME
// POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 PITCH CV 2
// IN 1                 PITCH CV 1 

/// FORMAT_7
/// There are seven samples, SAMPLE_1 through SAMPLE_7,
/// triggered by MIDI notes starting at middle C.  You can change the pitch
/// of SAMPLE_1 and SAMPLE_2 with the pots, as well as the total volume.
/// Set the volume such that when the samples play
/// simultaneously you don't have pops or clipping.
// POT 3                VOLUME
// POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 PITCH CV 2
// IN 1                 PITCH CV 1 

/// FORMAT_8
/// There are eight samples, SAMPLE_1 through SAMPLE_8,
/// triggered by MIDI notes starting at middle C.  You can change the pitch
/// of SAMPLE_1 and SAMPLE_2 with the pots, as well as the total volume.
/// Set the volume such that when the samples play
/// simultaneously you don't have pops or clipping.
// POT 3                VOLUME
// POT 2                PITCH 2         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// POT 1                PITCH 1         [CENTER: Original Pitch]        [Note GRAINS BUG ABOVE]
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 UNUSED
// IN 2                 PITCH CV 2
// IN 1                 PITCH CV 1 

/// FORMAT_10
/// NOTE: AT PRESENT THERE IS A BUG AND FORMAT_10 DOES NOT WORK.  IT IS COMMENTED OUT, DO NOT USE IT.
/// In this format there is a single sample, SAMPLE_1, but it is played
/// as a chord.  The pitch is specified by the MIDI note.  You can change the chord type 
/// and overall volume.  Note that the samples in the
/// chord will be different lengths -- you'll need to make sure you envelope them.
/// When the longest (lowest) sample has finished playing, the OUTPUT TRIGGER will be set.
/// Onlike other formats (except FORMAT_1), the pitch is volt/octave.
// POT 3                CHORD CHOICE
// POT 2                VOLUME
// POT 1                UNUSED
// GATE OUT             MIDI IN
// AUDIO IN             OPTIONAL POLYCHAIN OUT
// IN 3                 OUTPUT TRIGGER
// IN 2                 VOLUME CV
// IN 1                 UNUSED
//
/// CHORDS
///
/// The chords are, in order:
///
/// No Chord (one note, but perhaps FORMAT_1 would be a better option, cleaner and with more memory)
/// Intervals: minor 3, Major 3, 4, 5, minor 6, Major 6, minor 7, octave, octave + minor 3, octave + major 3, octave + 5
/// Triads: minor, minor first inversion, minor second inversion, Major, Major first inversion, Major second inversion
/// Sevenths: 7, minor 7, Major 7, diminished 7
/// Octave Triads: minor + octave, Major + octave  



/// .... AND WE'RE DONE!




#define CV_POT_IN1    A2 
#define CV_POT_IN2    A1
#define CV_POT3       A0
#define CV_IN3        A3
#define CV_AUDIO_IN   A4
#define CV_AUDIO_OUT  9
#define CV_GATE_OUT   8
#define RANDOM_PIN    A5


#include <MozziGuts.h>
#include <Sample.h>
#include "NeoSWSerial.h"   // you have to install this via the library manager
#include "parsemidi.c"
#include "emitmidi.c"

#define MIDI_RATE 31250
#define BLANK_SERIAL	  5		// Blank Serial Pin
#define PIN_UNUSED 255
NeoSWSerial softSerial(CV_GATE_OUT, BLANK_SERIAL, PIN_UNUSED);
midiParser parse;
midiEmitter emit;


// Mozzi's setFreq function (which we use for setting sample pitch)
// requires dividing by the total length of the sample as a float.
// We precompute the inverse lengths of Sample 0 and Sample 1 so we
// don't have to divide, but can multiply.
float inverseLengths0;
float inverseLengths1;

// When a pin goes high, and we are triggered, we need to indicate this
// so next time we check we don't think we're triggered a second time just
// because it's stayed high.  We then set this back to 0 when the pin has
// gone low.
uint16_t triggered[5] = { 0, 0, 0, 0, 0 };

// The current values of our three pots.
uint16_t pot[3];

// The smoothed estimates of our pitches for Samples 0 and 1,
// Start and End for Sample 0, and Volume for everyone else
#define UNDEFINED (-1)
int16_t previousPitch1 = UNDEFINED;
int16_t previousPitch2 = UNDEFINED;
int16_t previousStart = UNDEFINED;
int16_t previousEnd = UNDEFINED;
int16_t previousVolume = UNDEFINED;
uint8_t previousChord = 0;

#define HIGH_TRIGGER_BOUNDARY 200
#define LOW_TRIGGER_BOUNDARY 100


// I want a lookup table from 0...1024 which maps to 1/2 ... 2 exponentially.
// I don't have the memory for it in floats though, nor 1024 elements.  So
// we take 0...1024 and divide by 4 to get 0...255.  Then we look it up in FREQUENCIES.
// Finally we divide by 128.
const uint8_t FREQUENCIES[] = {
    64, 64, 64, 65, 65, 65, 66, 66, 66, 67, 67, 67, 68, 68, 69, 69, 69,
    70, 70, 70, 71, 71, 72, 72, 72, 73, 73, 74, 74, 74, 75, 75, 76, 76,
    76, 77, 77, 78, 78, 79, 79, 79, 80, 80, 81, 81, 82, 82, 82, 83, 83,
    84, 84, 85, 85, 86, 86, 87, 87, 88, 88, 89, 89, 90, 90, 91, 91, 91,
    92, 92, 93, 94, 94, 95, 95, 96, 96, 97, 97, 98, 98, 99, 99, 100, 100,
    101, 101, 102, 103, 103, 104, 104, 105, 105, 106, 107, 107, 108, 108,
    109, 109, 110, 111, 111, 112, 113, 113, 114, 114, 115, 116, 116, 117,
    118, 118, 119, 119, 120, 121, 121, 122, 123, 123, 124, 125, 125, 126,
    127, 128, 128, 129, 130, 130, 131, 132, 132, 133, 134, 135, 135, 136,
    137, 138, 138, 139, 140, 141, 141, 142, 143, 144, 144, 145, 146, 147,
    148, 148, 149, 150, 151, 152, 153, 153, 154, 155, 156, 157, 158, 158,
    159, 160, 161, 162, 163, 164, 165, 165, 166, 167, 168, 169, 170, 171,
    172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 182, 183, 184,
    185, 186, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199,
    200, 201, 202, 203, 205, 206, 207, 208, 209, 210, 211, 212, 214, 215,
    216, 217, 218, 219, 221, 222, 223, 224, 226, 227, 228, 229, 230, 232,
    233, 234, 236, 237, 238, 239, 241, 242, 243, 245, 246, 247, 249, 250,
    251, 253, 254};

// Computes the frequency for a given pitch.  We set it up so that "Normal Pitch"
// dominates the center region with a big sweet spot, and you have to get out of
// that sweet spot to start bending the pitch up or down.
float computeFrequency(uint16_t pitch, float inverseLength)
    {
    float freq = 1.0;   // dead center
    if (pitch >= 512 + 128)
        {
        freq = FREQUENCIES[(pitch - 128) >> 2] * (1.0 / 128.0);
        }
    else if (pitch <= 512 - 128)
        {
        freq = FREQUENCIES[(pitch + 128) >> 2] * (1.0 / 128.0);
        }
    return 16384 * inverseLength * freq;
    }



#if (FORMAT == FORMAT_10 || FORMAT == FORMAT_1)

PROGMEM const float frequencies[128] =
{
16.352, 17.3243, 18.3545, 19.4459, 20.6022, 21.8273, 23.1252,
24.5003, 25.9572, 27.5007, 29.136, 30.8685, 32.704, 34.6487, 36.709,
38.8918, 41.2045, 43.6546, 46.2504, 49.0006, 51.9144, 55.0014,
58.2719, 61.7369, 65.408, 69.2974, 73.418, 77.7837, 82.4089, 87.3092,
92.5009, 98.0013, 103.829, 110.003, 116.544, 123.474, 130.816,
138.595, 146.836, 155.567, 164.818, 174.618, 185.002, 196.003,
207.657, 220.005, 233.088, 246.948, 261.632, 277.189, 293.672,
311.135, 329.636, 349.237, 370.004, 392.005, 415.315, 440.011,
466.175, 493.895, 523.264, 554.379, 587.344, 622.269, 659.271,
698.474, 740.007, 784.01, 830.63, 880.022, 932.35, 987.791, 1046.53,
1108.76, 1174.69, 1244.54, 1318.54, 1396.95, 1480.01, 1568.02,
1661.26, 1760.04, 1864.7, 1975.58, 2093.06, 2217.52, 2349.38,
2489.08, 2637.09, 2793.89, 2960.03, 3136.04, 3322.52, 3520.09,
3729.4, 3951.16, 4186.11, 4435.03, 4698.75, 4978.15, 5274.17,
5587.79, 5920.06, 6272.08, 6645.04, 7040.17, 7458.8, 7902.33,
// Obviously beyond this it's moot
8372.22, 8870.06, 9397.5, 9956.31, 10548.3, 11175.6, 11840.1,
12544.2, 13290.1, 14080.3, 14917.6, 15804.7, 16744.4, 17740.1,
18795., 19912.6, 21096.7, 22351.2, 23680.2, 25088.3 
};

#define FREQUENCY(pitch) pgm_read_float_near(&frequencies[pitch])


// These are the semitone values for the chords.  
// The first number is the number of additional notes beyond the first
const uint8_t chords[24][4] = 
    { 
    {0, 0, 0, 0},                           // None
    {1, 3, 0, 0},                           // m3
    {1, 4, 0, 0},                           // M3
    {1, 5, 0, 0},                           // 4
    {1, 7, 0, 0},                           // 5
    {1, 8, 0, 0},                           // m6
    {1, 9, 0, 0},                           // M6
    {1, 10, 0, 0},                  // m7
    {1, 12, 0, 0},                  // Octave
    {1, 15, 0, 0},                  // Octave + m3
    {1, 16, 0, 0},                  // Octave + M3
    {1, 19, 0, 0},                  // Octave + 5
    {2, 3, 7, 0},                   // min
    {2, 4, 9, 0},                   // min-1
    {2, 5, 8, 0},                   // min-2
    {2, 4, 7, 0},                   // Maj
    {2, 3, 8, 0},                   // Maj-1
    {2, 5, 9, 0},                   // Maj-2
    {3, 4, 7, 10},          // 7
    {3, 3, 7, 10},          // min7
    {3, 4, 7, 11},          // Maj7
    {3, 3, 6, 9},           // dim7
    {3, 3, 7, 12},          // min+Oct
    {3, 4, 7, 12},          // Maj+Oct
    };
                

// Relative frequency ratios for each semitone
const float semitoneFrequencyRatios[] = 
    {
    1.0,
    1.0594630943592953,
    1.1224620483093730,
    1.1892071150027210,
    1.2599210498948732,
    1.3348398541700344,
    1.4142135623730951,
    1.4983070768766815,
    1.5874010519681994,
    1.6817928305074290,
    1.7817974362806785,
    1.8877486253633868,
    2.0,
    2.1189261887185906,
    2.2449240966187460,
    2.3784142300054420,
    2.5198420997897464,
    2.6696797083400687,
    2.8284271247461903,
    2.9966141537533630,
    3.1748021039363990,
    3.3635856610148580,
    3.5635948725613570,
    3.7754972507267740,
    4.0
    };
    
#define MEDIAN_OF_THREE(a,b,c) (((a) <= (b)) ? (((b) <= (c)) ? (b) : (((a) < (c)) ? (c) : (a))) : (((a) <= (c)) ? (a) : (((b) < (c)) ? (c) : (b))))
uint16_t pitchCV;
uint16_t tuneCV;
uint16_t pA;
uint16_t pB;
void initializeFrequency(uint8_t pitch, uint8_t tune)
    {
    pitchCV = mozziAnalogRead(pitch);
    tuneCV = mozziAnalogRead(tune);
    }
        
#define TRANSPOSE_BITS 0
#define TRANSPOSE_SEMITONES 0
#define TRANSPOSE_OCTAVES 0
#define LARGE_JUMP 32
#define SEMITONE 17
#define FREQ_COUNTER_MAX 4
uint8_t freqCounter = 0;
inline float getFrequency(uint8_t pitch, uint8_t tune)
    {
    tuneCV = (tuneCV * 15 + mozziAnalogRead(tune)) >> 4;
    uint16_t p = mozziAnalogRead(pitch);

    uint16_t diff = (p > pitchCV ? p - pitchCV : pitchCV - p);
    if (diff >= LARGE_JUMP)
        {
        pitchCV = p;            // jump right there
        freqCounter = FREQ_COUNTER_MAX;
        }
    else if (freqCounter > 0)
        {
        freqCounter--;
        pitchCV = (pitchCV + p) >> 1;
        pB = pA;
        pA = pitchCV;
        }
    else
        {
        uint16_t p1 = MEDIAN_OF_THREE(p, pA, pB);
        pB = pA;
        pA = p;
        pitchCV = (pitchCV * 7 + p1) >> 3;
        }
    int16_t finalPitch = pitchCV + (tuneCV >> 1) + TRANSPOSE_SEMITONES * 17 + TRANSPOSE_OCTAVES * 205 + TRANSPOSE_BITS;
    return FREQUENCY(finalPitch < 0 ? 0 : (finalPitch > 1535 ? 1535 : finalPitch));
    }

#endif





#include SAMPLE_1
Sample<DATA_LENGTH, 16384> sample0(DATA);
uint16_t lengths0 = DATA_LENGTH;
#if (FORMAT == FORMAT_10)
Sample<DATA_LENGTH, 16384> sample0a(DATA);
Sample<DATA_LENGTH, 16384> sample0b(DATA);
Sample<DATA_LENGTH, 16384> sample0c(DATA);
#endif
#undef DATA
#undef DATA_LENGTH

#if (FORMAT == FORMAT_2 || FORMAT == FORMAT_3 || FORMAT == FORMAT_4 || FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
#include SAMPLE_2
Sample<DATA_LENGTH, 16384> sample1(DATA);
uint16_t lengths1 = DATA_LENGTH;
#undef DATA
#undef DATA_LENGTH
#endif

#if (FORMAT == FORMAT_3 || FORMAT == FORMAT_4 || FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
#include SAMPLE_3
Sample<DATA_LENGTH, 16384> sample2(DATA);
uint16_t lengths2 = DATA_LENGTH;
#undef DATA
#undef DATA_LENGTH
#endif

#if (FORMAT == FORMAT_4 || FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
#include SAMPLE_4
Sample<DATA_LENGTH, 16384> sample3(DATA);
uint16_t lengths3 = DATA_LENGTH;
#undef DATA
#undef DATA_LENGTH
#endif

#if (FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 | FORMAT == FORMAT_8)
#include SAMPLE_5
Sample<DATA_LENGTH, 16384> sample4(DATA);
uint16_t lengths4 = DATA_LENGTH;
#undef DATA
#undef DATA_LENGTH
#endif

#if (FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
#include SAMPLE_6
Sample<DATA_LENGTH, 16384> sample5(DATA);
uint16_t lengths5 = DATA_LENGTH;
#undef DATA
#undef DATA_LENGTH
#endif

#if (FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
#include SAMPLE_7
Sample<DATA_LENGTH, 16384> sample6(DATA);
uint16_t lengths6 = DATA_LENGTH;
#undef DATA
#undef DATA_LENGTH
#endif

#if (FORMAT == FORMAT_8)
#include SAMPLE_8
Sample<DATA_LENGTH, 16384> sample7(DATA);
uint16_t lengths7 = DATA_LENGTH;
#undef DATA
#undef DATA_LENGTH
#endif

#define NOTE_ON_EMPTY (-1)
#define NOTE_OFF_EMPTY (-1)
#define NOTE_OFF_ALL (-2)
int8_t _noteOn = NOTE_ON_EMPTY;
int8_t _noteOff = NOTE_OFF_EMPTY;

//// DIGITAL OUT registers a trigger faster than the analog reads, particularly Analog In,
//// partly because the capacitors on them I think and partly because mozziAnalogRead
//// does a delayed read.  At any rate, to get Digital Out to line up with the others
//// in its triggering, we have to delay it three ticks.  We do that with a little countdown
//// timer here.
#define COUNTDOWN 4
uint8_t counter = 1;

#define TRIGGER_OUT_COUNTDOWN 2
uint8_t triggerOutCountdown = 0;



uint8_t playing = false;

#if (FORMAT == FORMAT_0)
inline void updateControl0()
    {
    // POT 3            UNUSED
    // POT 2            UNUSED
    // POT 1            UNUSED
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             UNUSED
    // IN 1             UNUSED
    
    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

	if (_noteOn != NOTE_ON_EMPTY)
		{
		sample0.start();
		_noteOn = NOTE_ON_EMPTY;
    playing = true;
		}
#ifdef LOOPING
	else if (_noteOff != NOTE_OFF_EMPTY)		// there is no way to stop or pause a sample in Mozzi 1
		{
		_noteOff = NOTE_OFF_EMPTY;
		_noteOn = NOTE_ON_EMPTY;
    playing = false;
		}
#endif

    }
#endif


#define INVERSE_MIDDLE_C_FREQUENCY (1.0 / 261.63)

#if (FORMAT == FORMAT_1)
int8_t lastNoteOn = NOTE_ON_EMPTY;
inline void updateControl1()
    {
    // POT 3            END 1
    // POT 2            START 1
    // POT 1            VOLUME
    // GATE OUT         MIDI IN
    // AUDIO IN        	UNUSED
    // IN 3             UNUSED
    // IN 2             UNUSED
    // IN 1             VOLUME CV
        
    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    //if (previousVolume == UNDEFINED) 
    //previousVolume = pot[0] = mozziAnalogRead(CV_POT_IN1);
    //else pot[0] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT_IN1)) >> 2;
    
	if (_noteOn != NOTE_ON_EMPTY)
		{
		//if (previousStart == UNDEFINED) 
		previousStart = pot[1] = mozziAnalogRead(CV_POT_IN2);
		//else pot[1] = previousStart = (previousStart * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;
		//if (previousEnd == UNDEFINED) 
		previousEnd = pot[2] = mozziAnalogRead(CV_POT3);
		//else pot[2] = previousEnd = (previousEnd * 7 + mozziAnalogRead(CV_POT3)) >> 3;

		lastNoteOn = _noteOn;
    	sample0.setFreq((float)(16384 * inverseLengths0 * INVERSE_MIDDLE_C_FREQUENCY * FREQUENCY(_noteOn)));
        sample0.setStart((pot[1] * (uint32_t)lengths0) >> 10);
    Serial.println((pot[1] * (uint32_t)lengths0) >> 10);
       if (pot[2] >= 996) sample0.setEnd(lengths0);            // guarantee that we can go to the very end
        else sample0.setEnd((pot[2] * (uint32_t)lengths0) >> 10);
		sample0.start();
        _noteOn = NOTE_ON_EMPTY;
    playing = true;
		}
#ifdef LOOPING
	else if (_noteOff == lastNoteOn && lastNoteOn != -1 || _noteOff == NOTE_OFF_ALL)		// there is no way to stop or pause a sample in Mozzi 1
		{
		_noteOff = NOTE_OFF_EMPTY;
		_noteOn = NOTE_ON_EMPTY;
		lastNoteOn = NOTE_ON_EMPTY;
   playing = false;
		}
#endif
    }
 #endif

#if (FORMAT == FORMAT_1A)
inline void updateControl1()
    {
    // POT 3            END
    // POT 2            START
    // POT 1            PITCH
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             UNUSED
    // IN 1             PITCH CV
        
    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousStart == UNDEFINED) previousStart = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousStart = (previousStart * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;
		if (previousEnd == UNDEFINED) previousEnd = pot[2] = mozziAnalogRead(CV_POT3);
		else pot[2] = previousEnd = (previousEnd * 7 + mozziAnalogRead(CV_POT3)) >> 3;

		sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
        sample0.setStart((pot[1] * (uint32_t)lengths0) >> 10);
        if (pot[2] >= 996) sample0.setEnd(lengths0);            // guarantee that we can go to the very end
        else sample0.setEnd((pot[2] * (uint32_t)lengths0) >> 10);
        sample0.start(); 
        _noteOn = NOTE_ON_EMPTY;
		}
#ifdef LOOPING
	else if (_noteOff != NOTE_OFF_EMPTY)		// there is no way to stop or pause a sample in Mozzi 1
		{
		_noteOff = NOTE_OFF_EMPTY;
		_noteOn = NOTE_ON_EMPTY;
		}
#endif
    }
 #endif

#if (FORMAT == FORMAT_2)
inline void updateControl2()
    {       
    // POT 3            VOLUME
    // POT 2            PITCH 2
    // POT 1            PITCH 1
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             PITCH CV 2
    // IN 1             PITCH CV 1 

    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[2] = mozziAnalogRead(CV_POT3);
    else pot[2] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT3)) >> 2;
        
	if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousPitch2 == UNDEFINED) previousPitch2 = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousPitch2 = (previousPitch2 * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;
    
    	if (_noteOn == 60)
			{
			sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
			sample0.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 61)
			{
			sample1.setFreq(computeFrequency(pot[1], inverseLengths1));
			sample1.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		}
    }
#endif


#if (FORMAT == FORMAT_3)
inline void updateControl3()
    {
    // POT 3            VOLUME
    // POT 2            PITCH 2
    // POT 1            PITCH 1
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             PITCH CV 2
    // IN 1             PITCH CV 1 

    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[2] = mozziAnalogRead(CV_POT3);
    else pot[2] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT3)) >> 2;
        
	if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousPitch2 == UNDEFINED) previousPitch2 = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousPitch2 = (previousPitch2 * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;

		if (_noteOn == 60)
			{
			sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
			sample0.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 61)
			{
			sample1.setFreq(computeFrequency(pot[1], inverseLengths1));
			sample1.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 62)
			{
			sample2.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		}
    }
#endif

#if (FORMAT == FORMAT_4)
inline void updateControl4()
    {
    // POT 3            VOLUME
    // POT 2            PITCH 2
    // POT 1            PITCH 1
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             PITCH CV 2
    // IN 1             PITCH CV 1 
        
    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[2] = mozziAnalogRead(CV_POT3);
    else pot[2] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT3)) >> 2;
        
	if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousPitch2 == UNDEFINED) previousPitch2 = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousPitch2 = (previousPitch2 * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;

		if (_noteOn == 60)
			{
			sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
			sample0.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 61)
			{
			sample1.setFreq(computeFrequency(pot[1], inverseLengths1));
			sample1.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 62)
			{
			sample2.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 63)
			{
			sample3.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		}
    }
#endif

#if (FORMAT == FORMAT_5)
inline void updateControl5()
    {
    // POT 3            VOLUME
    // POT 2            PITCH 2
    // POT 1            PITCH 1
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             PITCH CV 2
    // IN 1             PITCH CV 1 

    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[2] = mozziAnalogRead(CV_POT3);
    else pot[2] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT3)) >> 2;
        
	if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousPitch2 == UNDEFINED) previousPitch2 = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousPitch2 = (previousPitch2 * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;

		if (_noteOn == 60)
			{
			sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
			sample0.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 61)
			{
			sample1.setFreq(computeFrequency(pot[1], inverseLengths1));
			sample1.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 62)
			{
			sample2.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 63)
			{
			sample3.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 64)
			{
			sample4.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		}
    }
#endif


#if (FORMAT == FORMAT_6)
inline void updateControl6()
    {
    // POT 3            VOLUME
    // POT 2            PITCH 2
    // POT 1            PITCH 1
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             PITCH CV 2
    // IN 1             PITCH CV 1 

    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[2] = mozziAnalogRead(CV_POT3);
    else pot[2] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT3)) >> 2;
        
	if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousPitch2 == UNDEFINED) previousPitch2 = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousPitch2 = (previousPitch2 * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;

		if (_noteOn == 60)
			{
			sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
			sample0.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 61)
			{
			sample1.setFreq(computeFrequency(pot[1], inverseLengths1));
			sample1.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 62)
			{
			sample2.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 63)
			{
			sample3.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 64)
			{
			sample4.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 65)
			{
			sample5.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		}
    }
#endif

#if (FORMAT == FORMAT_7)
inline void updateControl7()
    {
    // POT 3            VOLUME
    // POT 2            PITCH 2
    // POT 1            PITCH 1
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             PITCH CV 2
    // IN 1             PITCH CV 1 

    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[2] = mozziAnalogRead(CV_POT3);
    else pot[2] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT3)) >> 2;
        
	if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousPitch2 == UNDEFINED) previousPitch2 = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousPitch2 = (previousPitch2 * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;

		if (_noteOn == 60)
			{
			sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
			sample0.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 61)
			{
			sample1.setFreq(computeFrequency(pot[1], inverseLengths1));
			sample1.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 62)
			{
			sample2.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 63)
			{
			sample3.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 64)
			{
			sample4.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 65)
			{
			sample5.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 66)
			{
			sample6.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		}
    }
#endif


#if (FORMAT == FORMAT_8)
inline void updateControl8()
    {
    // POT 3            VOLUME
    // POT 2            PITCH 2
    // POT 1            PITCH 1
    // GATE OUT         MIDI IN
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             PITCH CV 2
    // IN 1             PITCH CV 1 

    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[2] = mozziAnalogRead(CV_POT3);
    else pot[2] = previousVolume = (previousVolume * 3 + mozziAnalogRead(CV_POT3)) >> 2;
        
	if (_noteOn != NOTE_ON_EMPTY)
		{
		if (previousPitch1 == UNDEFINED) previousPitch1 = pot[0] = mozziAnalogRead(CV_POT_IN1);
		else pot[0] = previousPitch1 = (previousPitch1 * 7 + mozziAnalogRead(CV_POT_IN1)) >> 3;
		if (previousPitch2 == UNDEFINED) previousPitch2 = pot[1] = mozziAnalogRead(CV_POT_IN2);
		else pot[1] = previousPitch2 = (previousPitch2 * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;

		if (_noteOn == 60)
			{
			sample0.setFreq(computeFrequency(pot[0], inverseLengths0));
			sample0.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 61)
			{
			sample1.setFreq(computeFrequency(pot[1], inverseLengths1));
			sample1.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 62)
			{
			sample2.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 63)
			{
			sample3.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 64)
			{
			sample4.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 65)
			{
			sample5.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 66)
			{
			sample6.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		else if (_noteOn == 67)
			{
			sample7.start(); 
			_noteOn = NOTE_ON_EMPTY;
			}
		}
	}
#endif


#if (FORMAT == FORMAT_10)
uint8_t finalGain = 0;
uint8_t completed = false;
float lastFrequency = -1;
int8_t lastNoteOn = NOTE_ON_EMPTY;
inline void updateControl10()
    {       
    // POT 3            CHORD CHOICE
    // POT 2            VOLUME
    // POT 1            UNUSED
    // GATE OUT         MIDI IN
    // AUDIO IN         PITCH CV TUNE
    // IN 3             OUTPUT TRIGGER
    // IN 2             VOLUME CV
    // IN 1             UNUSED



    uint8_t val = softSerial.available();
	for(uint8_t i = 0; i < val; i++)
		{
		parseMidi(&parse, softSerial.read());
		}

    if (previousVolume == UNDEFINED) previousVolume = pot[1] = mozziAnalogRead(CV_POT_IN2);
    else pot[1] = previousVolume = (previousVolume * 7 + mozziAnalogRead(CV_POT_IN2)) >> 3;
    finalGain = pot[1] >>  4;			// 0...63
    int chord =  (mozziAnalogRead(CV_POT3) * 6) >> 8;    // 0...23

	if (_noteOn != NOTE_ON_EMPTY)
		{
		completed = false;
		digitalWrite(CV_IN3, 0);
		triggerOutCountdown = 0;  
		_noteOn = NOTE_ON_EMPTY;

		float f = FREQUENCY(_noteOn);
		if(f != lastFrequency || chord != previousChord)
			{
			lastFrequency = f;
			float frequency = ((float)(16384 * inverseLengths0 * INVERSE_MIDDLE_C_FREQUENCY * f));
			sample0.setFreq(frequency);
			
		  	if (chords[previousChord][0] > 0)
				{
				sample0a.setFreq(frequency * semitoneFrequencyRatios[chords[previousChord][1]]);
					//Serial.print("one");
				if (chords[previousChord][0] > 1)
					{
					sample0b.setFreq(frequency * semitoneFrequencyRatios[chords[previousChord][2]]);
					//Serial.print("two");
					if (chords[previousChord][0] > 2)
						{
						sample0c.setFreq(frequency * semitoneFrequencyRatios[chords[previousChord][3]]);
						//Serial.print("three");
						}
					}
				}
		  	}
       playing = true;
      previousChord = chord;
 
    sample0.start();
   sample0a.start(); 
    sample0b.start(); 
    sample0c.start();

    
    }
#ifdef LOOPING
	else if (_noteOff == lastNoteOn && lastNoteOn != -1 || _noteOff == NOTE_OFF_ALL)		// there is no way to stop or pause a sample in Mozzi 1
		{
		_noteOff = NOTE_OFF_EMPTY;
		_noteOn = NOTE_ON_EMPTY;
		lastNoteOn = NOTE_ON_EMPTY;
   playing = false;
		}
#endif
  
       // at present we trigger if the LONGEST sound is done playing.  Maybe that's not a good choice?
    if (!completed && !sample0.isPlaying())
      {
      completed = true;
      triggerOutCountdown = TRIGGER_OUT_COUNTDOWN;
      digitalWrite(CV_IN3, 1);
      }
    else if (triggerOutCountdown > 0)
        {
        if (triggerOutCountdown == 1)
			{
            digitalWrite(CV_IN3, 0);
          	}
        triggerOutCountdown--;
        }
    }
#endif







/*
** This routine converts from ulaw to 16 bit linear.
**
** Craig Reese: IDA/Supercomputing Research Center
** 29 September 1989
**
** References:
** 1) CCITT Recommendation G.711  (very difficult to follow)
** 2) MIL-STD-188-113,"Interoperability and Performance Standards
**     for Analog-to_Digital Conversion Techniques,"
**     17 February 1987
**
** Input: 8 bit ulaw sample
** Output: signed 16 bit linear sample
*/

/*
  #include <stdio.h>

  typedef unsigned char uint8_t;
  typedef signed short int16_t;

  const int16_t exp_lut[8] = {0,132,396,924,1980,4092,8316,16764};
  int16_t ulaw2linear(uint8_t ulawbyte)
  {
  ulawbyte = ~ulawbyte;
  uint8_t sign = (ulawbyte & 0x80);
  uint8_t exponent = (ulawbyte >> 4) & 0x07;
  uint8_t mantissa = ulawbyte & 0x0F;
  int16_t sample = exp_lut[exponent] + (mantissa << (exponent + 3));
  if (sign != 0) sample = -sample;
  return sample;
  }
  int main( int argc, char *argv[] )
  {
  for(int i = 0; i < 256; i++)
  {
  printf("%d, ", (ulaw2linear(i) * 244) >> 15);
  if (i % 16 == 15) printf("\n");
  }
*/




//// NOTE about ULAW.  ULAW is stupidly encoded: 0 encoded does not map to 0 output.  As a result
//// we cannot just use the lookup table below and call it a day, because when the sound is not
//// playing, Mozzi (of course) outputs a 0, which when we push it through the ULAW decoder
//// comes out as 32124.  That's a big DC offset, making a huge click when you start the sound.
//// Hence the CC(...) #define, which does the decoding but ALSO multiplies it against isPlaying()
//// to force it to zero when there's no sound.  C(...) is the actual decoder, plus tweaks for volume.
//// Note that I keep the result between -4K and 4K so we can add all five of the triggers together
//// in 16 bit.

#ifdef USE_ULAW
/*
  const int16_t __ULAW[] = {
  -32124, -31100, -30076, -29052, -28028, -27004, -25980, -24956, -23932, -22908, -21884, -20860, -19836, -18812, -17788, -16764, 
  -15996, -15484, -14972, -14460, -13948, -13436, -12924, -12412, -11900, -11388, -10876, -10364, -9852, -9340, -8828, -8316, 
  -7932, -7676, -7420, -7164, -6908, -6652, -6396, -6140, -5884, -5628, -5372, -5116, -4860, -4604, -4348, -4092, 
  -3900, -3772, -3644, -3516, -3388, -3260, -3132, -3004, -2876, -2748, -2620, -2492, -2364, -2236, -2108, -1980, 
  -1884, -1820, -1756, -1692, -1628, -1564, -1500, -1436, -1372, -1308, -1244, -1180, -1116, -1052, -988, -924, 
  -876, -844, -812, -780, -748, -716, -684, -652, -620, -588, -556, -524, -492, -460, -428, -396, 
  -372, -356, -340, -324, -308, -292, -276, -260, -244, -228, -212, -196, -180, -164, -148, -132, 
  -120, -112, -104, -96, -88, -80, -72, -64, -56, -48, -40, -32, -24, -16, -8, 0, 
  32124, 31100, 30076, 29052, 28028, 27004, 25980, 24956, 23932, 22908, 21884, 20860, 19836, 18812, 17788, 16764, 
  15996, 15484, 14972, 14460, 13948, 13436, 12924, 12412, 11900, 11388, 10876, 10364, 9852, 9340, 8828, 8316, 
  7932, 7676, 7420, 7164, 6908, 6652, 6396, 6140, 5884, 5628, 5372, 5116, 4860, 4604, 4348, 4092, 
  3900, 3772, 3644, 3516, 3388, 3260, 3132, 3004, 2876, 2748, 2620, 2492, 2364, 2236, 2108, 1980, 
  1884, 1820, 1756, 1692, 1628, 1564, 1500, 1436, 1372, 1308, 1244, 1180, 1116, 1052, 988, 924, 
  876, 844, 812, 780, 748, 716, 684, 652, 620, 588, 556, 524, 492, 460, 428, 396, 
  372, 356, 340, 324, 308, 292, 276, 260, 244, 228, 212, 196, 180, 164, 148, 132, 
  120, 112, 104, 96, 88, 80, 72, 64, 56, 48, 40, 32, 24, 16, 8, 0, 
  };
*/
// this version is 1/8 size 
const int16_t __ULAW2[] = {
    -4015, -3887, -3759, -3631, -3503, -3375, -3247, -3119, -2991, -2863, -2735, -2607, -2479, -2351, -2223, -2095,
    -1999, -1935, -1871, -1807, -1743, -1679, -1615, -1551, -1487, -1423, -1359, -1295, -1231, -1167, -1103, -1039, 
    -991, -959, -927, -895, -863, -831, -799, -767, -735, -703, -671, -639, -607, -575, -543, -511, 
    -487, -471, -455, -439, -423, -407, -391, -375, -359, -343, -327, -311, -295, -279, -263, -247, 
    -235, -227, -219, -211, -203, -195, -187, -179, -171, -163, -155, -147, -139, -131, -123, -115, 
    -109, -105, -101, -97, -93, -89, -85, -81, -77, -73, -69, -65, -61, -57, -53, -49, 
    -46, -44, -42, -40, -38, -36, -34, -32, -30, -28, -26, -24, -22, -20, -18, -16,
    -15, -14, -13, -12, -11, -10, -9, -8, -7, -6, -5, -4, -3, -2, -1, 0, 
    4015, 3887, 3759, 3631, 3503, 3375, 3247, 3119, 2991, 2863, 2735, 2607, 2479, 2351, 2223, 2095, 
    1999, 1935, 1871, 1807, 1743, 1679, 1615, 1551, 1487, 1423, 1359, 1295, 1231, 1167, 1103, 1039, 
    991, 959, 927, 895, 863, 831, 799, 767, 735, 703, 671, 639, 607, 575, 543, 511, 
    487, 471, 455, 439, 423, 407, 391, 375, 359, 343, 327, 311, 295, 279, 263, 247, 
    235, 227, 219, 211, 203, 195, 187, 179, 171, 163, 155, 147, 139, 131, 123, 115, 
    109, 105, 101, 97, 93, 89, 85, 81, 77, 73, 69, 65, 61, 57, 53, 49, 
    46, 44, 42, 40, 38, 36, 34, 32, 30, 28, 26, 24, 22, 20, 18, 16, 
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 
    };
// Gain is maximal at 8
// ranges (-4K .. 4K)...
#if (FORMAT == FORMAT_10)
inline int16_t C(int8_t value, uint8_t volume) { return (__ULAW2[value + 128]); }                      // too expensive
#else
inline int16_t C(int8_t value, uint8_t volume) { return ((__ULAW2[value + 128]) * volume) >> 3; } 
#endif
#else
#if (FORMAT == FORMAT_10)
inline int16_t C(int8_t value, uint8_t volume) { return ((value) * 32); }
#else
inline int16_t C(int8_t value, uint8_t volume) { return ((value * volume) * 32) >> 3; }
#endif
#endif
#define CC(sample, volume) (sample.isPlaying() * C(sample.next(), volume) )

uint16_t sum;



/** Maps -128 ... +127 to -168 ... +167 */ 
inline int16_t scaleAudioSmall(int16_t val)
	{
	return (val * 21) >> 4;
	}
	
/** Maps -128 ... +127 to -244 ... +170 */ 
inline int16_t scaleAudioSmallBiased(int16_t val)
	{
	return ((val * 13) >> 3) - 36;
	}

/** Maps -32768 ... +32767 to -168 ... +167 */ 
inline int16_t scaleAudio(int16_t val)
	{
	return ((val >> 5) * 21) >> 7;
	}
	
/** Maps -32768 ... +32767 to -244 ... +171 */ 
inline int16_t scaleAudioBiased(int16_t val)
	{
	return (((val >> 4) * 13) >> 7) - 36;
	}



#if (FORMAT == FORMAT_0)
inline int updateAudio0()
    {
    // POT 3            END 1
    // POT 2            START 1
    // POT 1            PITCH 1
    // GATE OUT         TRIGGER 1
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             UNUSED
    // IN 1             PITCH CV 1

// believe it or not, the background hum is lower when more samples are computing.
// so we add some dummy samples here.
/*   
sum += CC(sample1, GAIN_1);             // sum is to outwit the compiler
   sum += CC(sample2, GAIN_2);
   sum += CC(sample3, GAIN_3);
*/
   
#ifdef LOOPING
  if (!playing) return 0;   // there is no way to stop or pause a sample in Mozzi 1
#endif

    return scaleAudio(CC(sample0, GAIN_0) * 8);
    }
#endif

#if (FORMAT == FORMAT_1)
inline int updateAudio1()
    {
    // POT 3            END 1
    // POT 2            START 1
    // POT 1            PITCH 1
    // GATE OUT         TRIGGER 1
    // AUDIO IN         UNUSED
    // IN 3             UNUSED
    // IN 2             UNUSED
    // IN 1             PITCH CV 1

// believe it or not, the background hum is lower when more samples are computing.
// so we add some dummy samples here.
//   sum += CC(sample1, GAIN_1);             // sum is to outwit the compiler
//   sum += CC(sample2, GAIN_2);
//   sum += CC(sample3, GAIN_3);
   
#ifdef LOOPING
	if (!playing) return 0;		// there is no way to stop or pause a sample in Mozzi 1
#endif

    return scaleAudio(CC(sample0, GAIN_0) * 8);
    }
#endif

#if (FORMAT == FORMAT_1A)
inline int updateAudio1()
    {
    return scaleAudio(((CC(sample0, GAIN_0)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_2)
inline int updateAudio2()
    {
    return scaleAudio(((CC(sample0, GAIN_0) + 
    					CC(sample1, GAIN_1)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_3)
inline int updateAudio3()
    {
    return scaleAudio(((CC(sample0, GAIN_0) + 
    					CC(sample1, GAIN_1) + 
    					CC(sample2, GAIN_2)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_4)
inline int updateAudio4()
    {
    return scaleAudio(((CC(sample0, GAIN_0) + 
    					CC(sample1, GAIN_1) + 
    					CC(sample2, GAIN_2) + 
    					CC(sample3, GAIN_3)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_5)
inline int updateAudio5()
    {
    return scaleAudio(((CC(sample0, GAIN_0) + 
    					CC(sample1, GAIN_1) + 
    					CC(sample2, GAIN_2) + 
    					CC(sample3, GAIN_3) +
    					CC(sample4, GAIN_4)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_6)
inline int updateAudio6()
    {
    return scaleAudio(((CC(sample0, GAIN_0) + 
    					CC(sample1, GAIN_1) + 
    					CC(sample2, GAIN_2) + 
    					CC(sample3, GAIN_3) +
    					CC(sample4, GAIN_4) +
    					CC(sample5, GAIN_5)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_7)
inline int updateAudio7()
    {
    return scaleAudio(((CC(sample0, GAIN_0) + 
    					CC(sample1, GAIN_1) + 
    					CC(sample2, GAIN_2) + 
    					CC(sample3, GAIN_3) +
    					CC(sample4, GAIN_4) +
    					CC(sample5, GAIN_5) +
    					CC(sample6, GAIN_6)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_8)
inline int updateAudio8()
    {
    return scaleAudio(((CC(sample0, GAIN_0) + 
    					CC(sample1, GAIN_1) + 
    					CC(sample2, GAIN_2) + 
    					CC(sample3, GAIN_3) +
    					CC(sample4, GAIN_4) +
    					CC(sample5, GAIN_5) +
    					CC(sample6, GAIN_6) +
    					CC(sample7, GAIN_7)) * (uint32_t) pot[2]) >> 6);
    }
#endif

#if (FORMAT == FORMAT_10)
inline int updateAudio10()
    {
    // POT 3            CHORD CHOICE
    // POT 2            VOLUME
    // POT 1            PITCH 1
    // GATE OUT         TRIGGER 1
    // AUDIO IN         PITCH CV TUNE
    // IN 3             OUTPUT TRIGGER
    // IN 2             VOLUME CV
    // IN 1             PITCH CV
    
    uint8_t numNotes = chords[previousChord][0];
    //Serial.println(sample0.isPlaying());
    //Serial.println(sample0.next());
    int16_t out = CC(sample0, GAIN_0);
    if (numNotes > 0) 
    	{
    	out += CC(sample0a, GAIN_0);
	    if (numNotes > 1) 
	    	{
	    	out += CC(sample0b, GAIN_0);
	    	if (numNotes > 2)
	    		{
	    		out += CC(sample0c, GAIN_0);
	    		}
	    	}
	    }
    // The result is normally between -4K and +4K but potentially between -16K and +16K
    // We want to put it to between -32K and +32K,

  //Serial.println(out);

#ifdef LOOPING
  if (!playing) return 0;   // there is no way to stop or pause a sample in Mozzi 1
#endif

    return scaleAudio((out >> 3) * finalGain);
    }
#endif



void updateControl()
    {
#if (FORMAT == FORMAT_0)
    updateControl0();
#elif (FORMAT == FORMAT_1)
    updateControl1();
#elif (FORMAT == FORMAT_2)
    updateControl2();
#elif (FORMAT == FORMAT_3)
    updateControl3();
#elif (FORMAT == FORMAT_4)
    updateControl4();
#elif (FORMAT == FORMAT_5)
    updateControl5();
#elif (FORMAT == FORMAT_6)
    updateControl6();
#elif (FORMAT == FORMAT_7)
    updateControl7();
#elif (FORMAT == FORMAT_8)
    updateControl8();
#elif (FORMAT == FORMAT_10)
    updateControl10();
#endif
    }


int updateAudio()
    {
#if (FORMAT == FORMAT_0)
    return updateAudio0();
#elif (FORMAT == FORMAT_1)
    return updateAudio1();
#elif (FORMAT == FORMAT_2)
    return updateAudio2();
#elif (FORMAT == FORMAT_3)
    return updateAudio3();
#elif (FORMAT == FORMAT_4)
    return updateAudio4();
#elif (FORMAT == FORMAT_5)
    return updateAudio5();
#elif (FORMAT == FORMAT_6)
    return updateAudio6();
#elif (FORMAT == FORMAT_7)
    return updateAudio7();
#elif (FORMAT == FORMAT_8)
    return updateAudio8();
#elif (FORMAT == FORMAT_10)
return updateAudio10();
#endif
    }
        
void emitMidi(struct midiEmitter* emitter, unsigned char byte)
	{
	softSerial.write(byte);
	}

void setup()
    {
    Serial.begin(9600);
    startMozzi();

    inverseLengths0 = 1.0 / lengths0;
    sample0.setFreq(16384 / (float) lengths0);
    pinMode(CV_GATE_OUT, INPUT);
    pinMode(CV_AUDIO_IN, OUTPUT);

#ifdef LOOPING
sample0.setLoopingOn();
#endif


#if (FORMAT == FORMAT_10)
    initializeFrequency(CV_POT_IN1, CV_AUDIO_IN);
#ifdef LOOPING
  sample0.setLoopingOn();
  sample0a.setLoopingOn();
  sample0b.setLoopingOn();
  sample0c.setLoopingOn();
#endif
    pinMode(CV_IN3, OUTPUT);
    // updateControl();   // can't do it now, mozziAnalogRead isn't set up yet
#endif

#if (FORMAT == FORMAT_0)
      pinMode(CV_AUDIO_IN, OUTPUT);
#endif
   
#if (FORMAT == FORMAT_1)
    initializeFrequency(CV_POT_IN1, CV_AUDIO_IN);
    // updateControl();   // can't do it now, mozziAnalogRead isn't set up yet
#endif

#if (FORMAT == FORMAT_2 || FORMAT == FORMAT_3 || FORMAT == FORMAT_4 || FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
    inverseLengths1 = 1.0 / lengths1;
    sample1.setFreq(16384 / (float) lengths1);
#endif

#if (FORMAT == FORMAT_3 || FORMAT == FORMAT_4 || FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
    sample2.setFreq(16384 / (float) lengths2);
#endif

#if (FORMAT == FORMAT_4 || FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
    sample3.setFreq(16384 / (float) lengths3);
#endif

#if (FORMAT == FORMAT_5 || FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
    sample4.setFreq(16384 / (float) lengths4);
 #endif

#if (FORMAT == FORMAT_6 || FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
    sample5.setFreq(16384 / (float) lengths5);
#endif

#if (FORMAT == FORMAT_7 || FORMAT == FORMAT_8)
    sample6.setFreq(16384 / (float) lengths6);
#endif

#if (FORMAT == FORMAT_8)
    sample7.setFreq(16384 / (float) lengths7);
#endif

#ifdef LOOPING
   sample0.start();
#endif

	initializeParser(&parse, CHANNEL, 0, 1);
	initializeEmitter(&emit, 0);
	softSerial.begin(MIDI_RATE);
   
    }

void loop()
    {
    audioHook();
    }




void cc(midiParser* parser, unsigned char parameter, unsigned char value)
	{
	if (parameter == 120 || parameter == 123)	// All Sound Off or All Notes Off
		{
		_noteOn = NOTE_ON_EMPTY;
		_noteOff = NOTE_OFF_ALL;
		}
#ifdef POLY_CHAINING
	emitCC(&emit, parameter, value, getParserMIDIChannel(parser));
#endif
	}
	
	
void noteOn(midiParser* parser, unsigned char note, unsigned char velocity)
	{
#ifdef POLY_CHAINING
	if (_noteOn != NOTE_ON_EMPTY)	// we're already playing, pass it on
		{
		emit_noteOn(&emit, note, velocity, getParserMIDIChannel(parser));
		}
	else		
#endif
	_noteOn = note;
	}

void noteOff(midiParser* parser, unsigned char note, unsigned char velocity)
	{
	_noteOff = note;
#ifdef POLY_CHAINING
	else
		{
		emit_noteOffVel(&emit, note, velocity, getParserMIDIChannel(parser));
		}
#endif
	}
