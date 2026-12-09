//
//  JRecallCustomMessage.h
//  JuggleIM
//
//  Created by Fei Li on 2026/11/24.
//

#import <JuggleIM/JuggleIM.h>

NS_ASSUME_NONNULL_BEGIN

@interface JRecallCustomMessage : JMessageContent

@property (nonatomic, copy) NSString *senderId;
@property (nonatomic, assign) long long startTime;
@property (nonatomic, assign) long long endTime;

@end

NS_ASSUME_NONNULL_END
