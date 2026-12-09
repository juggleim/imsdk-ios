//
//  JRecallCustomMessage.m
//  JuggleIM
//
//  Created by Fei Li on 2026/11/24.
//

#import "JRecallCustomMessage.h"

@implementation JRecallCustomMessage

+ (NSString *)contentType {
    return @"jg:recallcustom";
}

- (void)decode:(NSData *)data {
    NSDictionary * json = [NSJSONSerialization JSONObjectWithData:data options:kNilOptions error:nil];
    if ([json[@"begin"] isKindOfClass:[NSNumber class]]) {
        self.startTime = [json[@"begin"] longLongValue];
    }
    if ([json[@"end"] isKindOfClass:[NSNumber class]]) {
        self.endTime = [json[@"end"] longLongValue];
    }
    if ([json[@"sender_id"] isKindOfClass:[NSString class]]) {
        self.senderId = json[@"sender_id"];
    }
}

+ (JMessageFlag)flags {
    return JMessageFlagIsCmd;
}

@end
