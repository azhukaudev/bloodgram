// Spelling, with the languages and the dictionary that the person has in macOS.
#include "door.h"

// It can throw, as Chromium and the original found, when another program broke the services of macOS.
static NSSpellChecker *checker(void) {
    @try { return NSSpellChecker.sharedSpellChecker; } @catch (id e) { return nil; }
}

// Gives [u32 start, u32 length] in bytes of UTF-8 for each wrong word.
uint64_t rg_mac_wrong_words(const uint8_t *data, size_t len) { @autoreleasepool {
    NSString *text = rg_string(data, len);
    NSMutableData *out = [NSMutableData new];
    NSUInteger seen = 0;
    uint32_t bytes = 0; // of what lies before `seen`
    // The whole text at once: macOS finds the language by the words around, and passes over links and names.
    for (NSTextCheckingResult *r in [checker() checkString:text range:NSMakeRange(0, text.length) types:NSTextCheckingTypeSpelling options:nil
                                    inSpellDocumentWithTag:0 orthography:nil wordCount:NULL]) {
        if (r.resultType != NSTextCheckingTypeSpelling || r.range.location < seen) continue;
        uint32_t one[2];
        one[0] = bytes + (uint32_t)[[text substringWithRange:NSMakeRange(seen, r.range.location - seen)] lengthOfBytesUsingEncoding:NSUTF8StringEncoding];
        one[1] = (uint32_t)[[text substringWithRange:r.range] lengthOfBytesUsingEncoding:NSUTF8StringEncoding];
        [out appendBytes:one length:sizeof one];
        bytes = one[0] + one[1];
        seen = NSMaxRange(r.range);
    }
    return rg_give(@[ out ]);
}}

// Strings: the text before the word, the word, the text after it
uint64_t rg_mac_suggestions(const uint8_t *data, size_t len) { @autoreleasepool {
    NSArray<NSData *> *all = rg_unpack(data, len);
    NSString *before = rg_text(all, 0), *word = rg_text(all, 1);
    NSString *text = [NSString stringWithFormat:@"%@%@%@", before, word, rg_text(all, 2)];
    NSArray *found = [checker() guessesForWordRange:NSMakeRange(before.length, word.length) inString:text language:nil inSpellDocumentWithTag:0];
    return rg_give(found.count > 5 ? [found subarrayWithRange:NSMakeRange(0, 5)] : found);
}}

// what: 0 is it learned, 1 learn it, 2 forget it, 3 pass over it until the program ends
int32_t rg_mac_word(int32_t what, const uint8_t *data, size_t len) { @autoreleasepool {
    NSString *word = rg_string(data, len);
    switch (what) {
        case 1: [checker() learnWord:word]; break;
        case 2: [checker() unlearnWord:word]; break;
        case 3: [checker() ignoreWord:word inSpellDocumentWithTag:0]; break;
    }
    return [checker() hasLearnedWord:word];
}}
