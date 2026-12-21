/*  HBFilter+UIAdditions.m $

 This file is part of the HandBrake source code.
 Homepage: <http://handbrake.fr/>.
 It may be used under the terms of the GNU General Public License. */

#import "HBFilter+UIAdditions.h"
#import "HBLocalizationUtilities.h"
#import "HBFilters.h"

#import "handbrake/handbrake.h"

///  Converts a hb_filter_param_t * array to a NSArray of NSString.
///  @param f a function which returns a hb_filter_param_t * array
///  @return a NSArray that contains the name field of hb_filter_param_t.
static NSArray<NSString *> * filterParamsToNamesArray(hb_filter_param_t * (f)(int), int filter_id)
{
    NSMutableArray *presets = [NSMutableArray array];

    for (hb_filter_param_t *preset = f(filter_id); preset != NULL && preset->short_name != NULL; preset++)
    {
        NSString *name = @(preset->name);
        if ([name isEqualToString:@"Off"])
        {
            continue;
        }
        else if ([name isEqualToString:@"Custom"])
        {
            name = NSLocalizedStringFromTableInBundle(@"Custom", nil, [NSBundle bundleForClass:[HBFilter class]], "HBFilters -> custom display name");
        }
        else if ([name isEqualToString:@"Default"])
        {
            name = NSLocalizedStringFromTableInBundle(@"Default", nil, [NSBundle bundleForClass:[HBFilter class]], "HBFilters -> default display name");
        }
        [presets addObject:name];
    }

    return [presets copy];
}

///  Converts a hb_filter_param_t * array to a NSDictionary, with name as the key and short_name as the value.
///  @param f a function which returns a hb_filter_param_t * array
///  @return a NSDictionary
static NSDictionary * filterParamsToNamesDict(hb_filter_param_t * (f)(int), int filter_id) {
    NSMutableDictionary *presets = [NSMutableDictionary dictionary];

    for (hb_filter_param_t *preset = f(filter_id); preset != NULL && preset->name != NULL; preset++)
    {
        NSString *name = @(preset->name);
        if ([name isEqualToString:@"Off"]) {
            name = NSLocalizedStringFromTableInBundle(@"Off", nil, [NSBundle bundleForClass:[HBFilter class]], "HBFilters -> off display name");
        }
        else if ([name isEqualToString:@"Custom"]) {
            name = NSLocalizedStringFromTableInBundle(@"Custom", nil, [NSBundle bundleForClass:[HBFilter class]], "HBFilters -> custom display name");
        }
        else if ([name isEqualToString:@"Default"]) {
            name = NSLocalizedStringFromTableInBundle(@"Default", nil, [NSBundle bundleForClass:[HBFilter class]], "HBFilters -> default display name");
        }
        [presets setObject:@(preset->short_name) forKey:name];
    }

    return [presets copy];
}


@implementation HBFilter (UIAdditions)

- (BOOL)customSelected
{
    return [self.preset isEqualToString:@"custom"];
}

+ (NSSet<NSString *> *)keyPathsForValuesAffectingCustomSelected
{
    return [NSSet setWithObjects:@"preset", nil];
}

+ (NSString *)localizedNameForFilterID:(int)filterID
{
    switch (filterID)
    {
        case HB_FILTER_DETELECINE:
            return HBKitLocalizedString(@"Detelecine", @"Filter name");
        case HB_FILTER_COMB_DETECT:
            return HBKitLocalizedString(@"Comb Detect", @"Filter name");
        case HB_FILTER_DECOMB:
            return HBKitLocalizedString(@"Decomb", @"Filter name");
        case HB_FILTER_YADIF:
            return HBKitLocalizedString(@"Yadif", @"Filter name");
        case HB_FILTER_BWDIF:
            return HBKitLocalizedString(@"Bwdif", @"Filter name");
        case HB_FILTER_DEBLOCK:
            return HBKitLocalizedString(@"Deblock", @"Filter name");
        case HB_FILTER_DEBAND:
            return HBKitLocalizedString(@"Deband", @"Filter name");
        case HB_FILTER_DENOISE:
            return HBKitLocalizedString(@"HQDN3D", @"Filter name");
        case HB_FILTER_BM3D:
            return HBKitLocalizedString(@"BM3D", @"Filter name");
        case HB_FILTER_NLMEANS:
            return HBKitLocalizedString(@"NLMeans", @"Filter name");
        case HB_FILTER_CHROMA_SMOOTH:
            return HBKitLocalizedString(@"Chroma Smooth", @"Filter name");
        case HB_FILTER_LAPSHARP:
            return HBKitLocalizedString(@"Lapsharp", @"Filter name");
        case HB_FILTER_UNSHARP:
            return HBKitLocalizedString(@"Unsharp", @"Filter name");
        case HB_FILTER_GRAYSCALE:
            return HBKitLocalizedString(@"Grayscale", @"Filter name");
        case HB_FILTER_COLORSPACE:
            return HBKitLocalizedString(@"Colorspace", @"Filter name");
        case HB_AUDIO_FILTER_ADECLICK:
            return HBKitLocalizedString(@"Declick", @"Filter name");
        case HB_AUDIO_FILTER_ADECLIP:
            return HBKitLocalizedString(@"Declip", @"Filter name");
        case HB_AUDIO_FILTER_AFFTDN:
            return HBKitLocalizedString(@"FFT Denoiser", @"Filter name");
        case HB_AUDIO_FILTER_ANLMDN:
            return HBKitLocalizedString(@"NLMeans Denoise", @"Filter name");
        case HB_AUDIO_FILTER_AGATE:
            return HBKitLocalizedString(@"Noise Gate", @"Filter name");
        case HB_AUDIO_FILTER_ACOMPRESSOR:
            return HBKitLocalizedString(@"Compressor", @"Filter name");
        case HB_AUDIO_FILTER_ALIMITER:
            return HBKitLocalizedString(@"Limiter", @"Filter name");
        case HB_AUDIO_FILTER_DIALOGUENHANCE:
            return HBKitLocalizedString(@"Dialogue Enhance", @"Filter name");
        case HB_AUDIO_FILTER_CROSSFEED:
            return HBKitLocalizedString(@"Headphone Crossfeed", @"Filter name");
        case HB_AUDIO_FILTER_STEREOWIDEN:
            return HBKitLocalizedString(@"Stereo Widening", @"Filter name");
        case HB_AUDIO_FILTER_LOUDNORM:
            return HBKitLocalizedString(@"Loudness Normalization", @"Filter name");
        case HB_FILTER_INVALID:
        default:
            return @(hb_filter_get_name(filterID));
    }
}

- (NSString *)localizedName
{
    return [HBFilter localizedNameForFilterID:self.filterID];
}

- (NSArray<NSString *> *)presets
{
    return filterParamsToNamesArray(hb_filter_param_get_presets, self.filterID);
}

- (NSArray<NSString *> *)tunes
{
    return filterParamsToNamesArray(hb_filter_param_get_tunes, self.filterID);
}

+ (NSSet<NSString *> *)keyPathsForValuesAffectingTunesAvailable
{
    return [NSSet setWithObjects:@"preset", nil];
}

- (BOOL)tunesAvailable
{
    return [filterParamsToNamesArray(hb_filter_param_get_tunes, self.filterID) count] != 0 && self.customSelected == NO;
}

@end

@implementation HBGenericDictionaryTransformer

+ (Class)transformedValueClass
{
    return [NSString class];
}

- (id)transformedValue:(id)value
{
    if (value)
    {
        return [[self.dict allKeysForObject:value] firstObject];
    }
    else
    {
        return nil;
    }
}

+ (BOOL)allowsReverseTransformation
{
    return YES;
}

- (id)reverseTransformedValue:(id)value
{
    return [self.dict valueForKey:value];
}

@end

@implementation HBFilterTuneTransformer

- (instancetype)initWithWithFilterID:(int)filterID
{
    if (self = [super init])
    {
        self.dict = filterParamsToNamesDict(hb_filter_param_get_tunes, filterID);
    }

    return self;
}

@end

@implementation HBFilterPresetTransformer

- (instancetype)initWithWithFilterID:(int)filterID
{
    if (self = [super init])
    {
        self.dict = filterParamsToNamesDict(hb_filter_param_get_presets, filterID);
    }

    return self;
}

@end
