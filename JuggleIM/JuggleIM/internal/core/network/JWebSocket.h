//
//  JWebSocket.h
// JuggleIM
//
//  Created by Nathan on 2023/11/29.
//

#import <Foundation/Foundation.h>
#import "JuggleIMConst.h"
#import "JuggleIMConstInternal.h"
#import "JMessageContent.h"
#import "JConversation.h"
#import "JConcreteMessage.h"
#import "JConcreteConversationInfo.h"
#import "JMergeInfo.h"
#import "JUploadEnum.h"
#import "JUploadQiNiuCred.h"
#import "JUploadPreSignCred.h"
#import "JChatroomAttributeItem.h"
#import "JPushData.h"
#import "JRtcRoom.h"
#import "JGroupMessageReadInfoDetail.h"
#import "JE2EEInfo.h"
#import "JPBData.h"

NS_ASSUME_NONNULL_BEGIN

@protocol JWebSocketConnectDelegate <NSObject>
- (void)connectCompleteWithCode:(JErrorCodeInternal)error
                         userId:(NSString *)userId
                        session:(NSString *)session
                     enableE2EE:(BOOL)enableE2EE
               mentionClearType:(int)mentionClearType
                          extra:(NSString *)extra;
- (void)disconnectWithCode:(JErrorCodeInternal)error
                     extra:(NSString *)extra;
- (void)webSocketDidFail;
- (void)webSocketDidClose;
- (void)webSocketDidTimeOut;
@end

@protocol JWebSocketMessageDelegate <NSObject>
- (BOOL)messageDidReceive:(JConcreteMessage *)message;
- (void)syncNotify:(long long)syncTime;
- (void)syncChatroomNotify:(NSString *)chatroomId
                      time:(long long)syncTime;
- (void)messageDidSend:(NSString *)messageId
                  time:(long long)timestamp
                 seqNo:(long long)seqNo
             clientUid:(NSString *)clientUid
           contentType:(nullable NSString *)contentType
               content:(nullable JMessageContent *)content
      groupMemberCount:(int)count;
@end

@protocol JWebSocketChatroomDelegate <NSObject>
- (void)syncChatroomAttrNotify:(NSString *)chatroomId
                          time:(long long)syncTime;
- (void)attributesDidSync:(NSArray <JChatroomAttributeItem *> *)items
              forChatroom:(NSString *)chatroomId
                     code:(JErrorCodeInternal)code;
- (void)chatroomDidDestroy:(NSString *)chatroomId;
- (void)chatroomDidQuit:(NSString *)chatroomId;
- (void)chatroomDidKick:(NSString *)chatroomId;
@end

@protocol JWebSocketCallDelegate <NSObject>
- (void)callDidInvite:(JRtcRoom *)room
              inviter:(JUserInfo *)inviter
          targetUsers:(NSArray <JUserInfo *> *)targetUsers;
// User actively hangs up.
- (void)callDidHangup:(JRtcRoom *)room
                 user:(JUserInfo *)user;
// User goes offline or is kicked out of the call.
- (void)callDidQuit:(JRtcRoom *)room
            members:(NSArray <JCallMember *> *)members;
- (void)callDidAccept:(JRtcRoom *)room
                 user:(JUserInfo *)user;
- (void)roomDidDestroy:(JRtcRoom *)room;
- (void)userDidJoin:(NSArray <JCallMember *> *)users
             inRoom:(JRtcRoom *)room;
@end

@interface JWebSocket : NSObject
@property (nonatomic, assign) long long timeDifference;

- (instancetype)initWithSendQueque:(dispatch_queue_t)sendQueue
                      receiveQueue:(dispatch_queue_t)receiveQueue;
- (void)connect:(NSString *)appKey
          token:(NSString *)token
      pushToken:(NSString *)pushToken
      voipToken:(NSString *)voipToken
        servers:(NSArray *)servers
        signKey:(NSString *)signKey
        headers:(NSDictionary <NSString *, NSString *> *)headers
         noKick:(BOOL)noKick;

- (void)disconnect:(BOOL)needPush;

- (void)reset;

- (void)startHeartbeat;

- (void)stopHeartbeat;

- (void)heartbeatTimeOut;

- (void)pushRemainCmdAndCallbackError;

- (void)setConnectDelegate:(id<JWebSocketConnectDelegate>)delegate;

- (void)setMessageDelegate:(id<JWebSocketMessageDelegate>)delegate;

- (void)setChatroomDelegate:(id<JWebSocketChatroomDelegate>)delegate;

- (void)setCallDelegate:(id<JWebSocketCallDelegate>)delegate;

- (void)setMessagePreprocessor:(id<JMessagePreprocessor>)preprocessor;

- (void)setE2EEProvider:(id<JE2EEProvider>)provider;

- (void)sendIMMessage:(JConcreteMessage *)message
            mergeInfo:(JMergeInfo *)mergeInfo
          isBroadcast:(BOOL)isBroadcast
               userId:(NSString *)userId
        currentPubKey:(NSData *)currentPubKey
        currentPriKey:(NSData *)currentPriKey
         e2eeInfoList:(NSArray<JE2EEInfo *> *)e2eeInfoList
              success:(void (^)(long long clientMsgNo, NSString *msgId, long long timestamp, long long seqNo,  NSString * _Nullable contentType, JMessageContent * _Nullable content, int groupMemberCount))successBlock
                error:(void (^)(JErrorCodeInternal errorCode, long long clientMsgNo))errorBlock;

- (void)recallMessage:(NSString *)messageId
               extras:(NSDictionary *)extras
         conversation:(JConversation *)conversation
            timestamp:(long long)timestamp
              success:(void (^)(long long timestamp))successBlock
                error:(void (^)(JErrorCodeInternal errorCode))errorBlock;

- (void)updateMessage:(NSString *)messageId
              content:(JMessageContent *)content
         conversation:(JConversation *)conversation
            timestamp:(long long)timestamp
             msgSeqNo:(long long)msgSeqNo
              success:(void (^)(long long timestamp))successBlock
                error:(void (^)(JErrorCodeInternal errorCode))errorBlock;

- (void)sendReadReceipt:(NSArray <NSString *> *)messageIds
         inConversation:(JConversation *)conversation
                success:(void (^)(long long timestamp))successBlock
                  error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)syncMessagesWithReceiveTime:(long long)receiveTime
                           sendTime:(long long)sendTime
                             userId:(NSString *)userId
                            success:(void (^)(NSArray *messages, BOOL isFinished))successBlock
                              error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)queryHisMsgsFrom:(JConversation *)conversation
               startTime:(long long)startTime
                   count:(int)count
               direction:(JPullDirection)direction
            contentTypes:(nullable NSArray <NSString *> *)contentTypes
                 success:(void (^)(NSArray *messages, BOOL isFinished))successBlock
                   error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)queryHisMsgsByIds:(NSArray <NSString *> *)messageIds
           inConversation:(JConversation *)conversation
                  success:(void (^)(NSArray <JConcreteMessage *> *messages, BOOL isFinished))successBlock
                    error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)syncConversations:(long long)startTime
                    count:(int)count
                   userId:(NSString *)userId
                  success:(void (^)(NSArray *conversations, NSArray *deletedConversations, BOOL isFinished))successBlock
                    error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)deleteConversationInfo:(JConversation *)conversation
                        userId:(NSString *)userId
                       success:(void (^)(long long timestamp))successBlock
                         error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)clearUnreadCount:(JConversation *)conversation
                  userId:(NSString *)userId
                msgIndex:(long long)msgIndex
                   msgId:(NSString *)msgId
               timestamp:(long long)timestamp
                 success:(void (^)(long long timestamp))successBlock
                   error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getGroupMessageReadInfoDetail:(NSString *)messageId
                       inConversation:(JConversation *)conversation
                              success:(void (^)(JGroupMessageReadInfoDetail *detail))successBlock
                                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)setMute:(BOOL)isMute
 inConversation:(JConversation *)conversation
         userId:(NSString *)userId
        success:(void (^)(long long timestamp))successBlock
          error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)setTop:(BOOL)isTop
inConversation:(JConversation *)conversation
        userId:(NSString *)userId
       success:(void (^)(long long timestamp))successBlock
         error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)createConversationInfo:(JConversation *)conversation
                        userId:(NSString *)userId
                       success:(void (^)(JConcreteConversationInfo * conversationInfo, long long timestamp))successBlock
                         error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getMergedMessageList:(NSString *)messageId
                        time:(long long)timestamp
                       count:(int)count
                   direction:(JPullDirection)direction
                     success:(void (^)(NSArray<JConcreteMessage *> *messages, BOOL isFinished))successBlock
                       error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getMentionMessages:(JConversation *)conversation
                      time:(long long)time
                     count:(int)count
                 direction:(JPullDirection)direction
             lastReadIndex:(long long)lastReadIndex
                onlyUnread:(BOOL)onlyUnread
                   success:(void (^)(NSArray<JConcreteMessage *> *messages, BOOL isFinished))successBlock
                     error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)setMessageTop:(BOOL)isTop
            messageId:(NSString *)messageId
         conversation:(JConversation *)conversation
              success:(void (^)(long long timestamp))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getTopMessage:(JConversation *)conversation
              success:(void (^)(JConcreteMessage *message, JUserInfo *userInfo, long long timestamp))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)addFavoriteMessages:(NSArray <JMessage *> *)messageList
                     userId:(NSString *)userId
                    success:(void (^)(long long timestamp))successBlock
                      error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)removeFavoriteMessages:(NSArray <JMessage *> *)messageList
                        userId:(NSString *)userId
                       success:(void (^)(long long timestamp))successBlock
                         error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getFavoriteMessagesWithOffset:(NSString *)offset
                                limit:(int)limit
                               userId:(NSString *)userId
                              success:(void (^)(NSArray <JFavoriteMessage *> *messageList, NSString *offset))successBlock
                                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)registerPushToken:(NSString *)token
                   userId:(NSString *)userId
                  success:(void (^)(void))successBlock
                    error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)registerVoIPToken:(NSString *)token
                   userId:(NSString *)userId
                  success:(void (^)(void))successBlock
                    error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)clearTotalUnreadCount:(NSString *)userId
                         time:(long long)time
                      success:(void (^)(long long timestamp))successBlock
                        error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)deleteMessage:(JConversation *)conversation
              msgList:(NSArray <JConcreteMessage *> *)msgList
          forAllUsers:(BOOL)forAllUsers
              success:(void (^)(long long timestamp))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)clearHistoryMessage:(JConversation *)conversation
                       time:(long long)time
                forAllUsers:(BOOL)forAllUsers
                    success:(void (^)(long long timestamp))successBlock
                      error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getUploadFileCred:(NSString *)userId
                 fileType:(JUploadFileType)fileType
                      ext:(NSString *)ext
                  success:(void (^)(JUploadOssType ossType, JUploadQiNiuCred * qiNiuCred, JUploadPreSignCred * preSignCred))successBlock
                    error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)setGlobalMute:(BOOL)isMute
               userId:(NSString *)userId
             timezone:(NSString *)timezone
              periods:(NSArray <JTimePeriod *> *)periods
              success:(void (^)(long long timestamp))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getGlobalMute:(NSString *)userId
              success:(void (^)(BOOL isMute, NSString *timezone, NSArray <JTimePeriod *> *periods))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)joinChatroom:(NSString *)chatroomId
        isAutoCreate:(BOOL)isAutoCreate
             success:(void (^)(long long timestamp))successBlock
               error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)quitChatroom:(NSString *)chatroomId
             success:(void (^)(long long timestamp))successBlock
               error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)setUnread:(JConversation *)conversation
           userId:(NSString *)userId
          success:(void (^)(long long timestamp))successBlock
            error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)syncChatroomMessagesWithTime:(long long)syncTime
                          chatroomId:(NSString *)chatroomId
                              userId:(NSString *)userId
                    prevMessageCount:(int)count
                             success:(void (^)(NSArray *messages, BOOL isFinished))successBlock
                               error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)syncChatroomAttributesWithTime:(long long)syncTime
                            chatroomId:(NSString *)chatroomId
                                userId:(NSString *)userId;

- (void)getFirstUnreadMessage:(JConversation *)conversation
                      success:(void (^)(NSArray<JConcreteMessage *> *messages, BOOL isFinished))successBlock
                        error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)setAttributes:(NSDictionary <NSString *, NSString *> *)attributes
          forChatroom:(NSString *)chatroomId
             complete:(void (^)(JErrorCodeInternal code, NSArray <JChatroomAttributeItem *> *items))completBlock;

- (void)removeAttributes:(NSArray <NSString *> *)keys
             forChatroom:(NSString *)chatroomId
                complete:(void (^)(JErrorCodeInternal code, NSArray <JChatroomAttributeItem *> *items))completeBlock;

- (void)pushSwitch:(BOOL)enablePush
            userId:(NSString *)userId;

- (void)uploadLogStatus:(int)result
                 userId:(NSString *)userId
              messageId:(NSString *)messageId
                    url:(NSString *)url;

- (void)setLanguage:(NSString *)language
             userId:(NSString *)userId
            success:(void (^)(void))successBlock
              error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)getLanguage:(NSString *)userId
            success:(void (^)(NSString *))successBlock
              error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)addMessageReaction:(NSString *)messageId
              conversation:(JConversation *)conversation
                reactionId:(NSString *)reactionId
                    userId:(NSString *)userId
                   success:(void (^)(long long timestamp))successBlock
                     error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)removeMessageReaction:(NSString *)messageId
                 conversation:(JConversation *)conversation
                   reactionId:(NSString *)reactionId
                       userId:(NSString *)userId
                      success:(void (^)(long long timestamp))successBlock
                        error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getMessagesReaction:(NSArray <NSString *> *)messageIdList
               conversation:(JConversation *)conversation
                    success:(void (^)(NSArray <JMessageReaction *> *reactionList))successBlock
                      error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)createConversationTag:(NSString *)tagId
                         name:(NSString *)name
                       userId:(NSString *)userId
                      success:(void (^)(long long timestamp))successBlock
                        error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)destroyConversationTag:(NSString *)tagId
                        userId:(NSString *)userId
                       success:(void (^)(long long timestamp))successBlock
                         error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)updateConversationTagName:(NSString *)name
                            forId:(NSString *)tagId
                           userId:(NSString *)userId
                          success:(void (^)(long long timestamp))successBlock
                            error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)getConversationTagList:(NSString *)userId
                       success:(void (^)(NSArray <JConversationTagInfo *> *tagList))successBlock
                         error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)addConversationList:(NSArray <JConversation *> *)conversationList
                      toTag:(NSString *)tagId
                     userId:(NSString *)userId
                    success:(void (^)(long long timestamp))successBlock
                      error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)removeConversationList:(NSArray <JConversation *> *)conversations
                       fromTag:(NSString *)tagId
                        userId:(NSString *)userId
                       success:(void (^)(long long timestamp))successBlock
                         error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)fetchUserInfo:(NSString *)userId
              success:(void (^)(JUserInfo *))successBlock
                error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)fetchGroupInfo:(NSString *)groupId
               success:(void (^)(JGroupInfo *groupInfo))successBlock
                 error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)fetchFriendInfo:(NSString *)userId
          currentUserId:(NSString *)currentUserId
                success:(void (^)(JFriendInfo * _Nullable friendInfo))successBlock
                  error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getUserStatus:(NSArray <NSString *> *)userIdList
        currentUserId:(NSString *)currentUserId
              success:(void (^)(NSArray <JUserStatus *> *statusList))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getPubKeys:(NSString *)userId
     currentUserId:(NSString *)currentUserId
           success:(void (^)(NSArray <JE2EEInfo *> *infoList))successBlock
             error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)uploadPubKey:(NSData *)pubKey
            deviceId:(NSString *)deviceId
       currentUserId:(NSString *)currentUserId
             success:(void (^)(void))successBlock
               error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)sendPing;

#pragma mark - Call
- (void)callInvite:(NSString *)callId
       isMultiCall:(BOOL)isMultiCall
         mediaType:(JCallMediaType)mediaType
      conversation:(JConversation *)conversation
      targetIdList:(NSArray <NSString *>*)userIdList
        engineType:(NSUInteger)engineType
             extra:(NSString *)extra
           success:(void (^)(NSString * token, NSString *url))successBlock
             error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)callHangup:(NSString *)callId
           success:(void (^)(void))successBlock
             error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)callAccept:(NSString *)callId
           success:(void (^)(NSString * token, NSString *url))successBlock
             error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)callConnected:(NSString *)callId
              success:(void (^)(void))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)callJoin:(NSString *)callId
         success:(void (^)(NSArray <JRtcRoom *> *))successBlock
           error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)getConversationCallInfo:(JConversation *)conversation
                         userId:(NSString *)userId
                        success:(void (^)(JCallInfo *))successBlock
                          error:(void (^)(JErrorCodeInternal))errorBlock;

- (void)queryCallRooms:(NSString *)userId
               success:(void (^)(NSArray <JRtcRoom *>*))successBlock
                 error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)queryCallRoom:(NSString *)roomId
              success:(void (^)(NSArray <JRtcRoom *>*))successBlock
                error:(void (^)(JErrorCodeInternal code))errorBlock;

- (void)rtcPing:(NSString *)callId;

@end

NS_ASSUME_NONNULL_END
