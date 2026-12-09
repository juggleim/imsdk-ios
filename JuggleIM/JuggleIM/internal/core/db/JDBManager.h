//
//  JDBManager.h
// JuggleIM
//
//  Created by Nathan on 2023/12/8.
//

#import <Foundation/Foundation.h>
#import "JConcreteConversationInfo.h"
#import "JConcreteMessage.h"
#import "JGroupMessageReadInfo.h"
#import "JSearchConversationsResult.h"
#import "JGetConversationOptions.h"
#import "JE2EEInfo.h"

NS_ASSUME_NONNULL_BEGIN

@interface JDBManager : NSObject

- (BOOL)openIMDB:(NSString *)appKey
          userId:(NSString *)userId;
- (void)closeIMDB;
- (BOOL)isOpen;

#pragma mark - profile table
- (long long)getConversationSyncTime;
- (long long)getMessageSendSyncTime;
- (long long)getMessageReceiveSyncTime;
- (NSData *)getE2EEPubKey;
- (NSData *)getE2EEPriKey;

- (void)setConversationSyncTime:(long long)time;
- (void)setMessageSendSyncTime:(long long)time;
- (void)setMessageReceiveSyncTime:(long long)time;
- (void)setE2EEWithPubKey:(NSData *)pubKey
                   priKey:(NSData *)priKey;

#pragma mark - conversation table
- (void)insertConversations:(NSArray<JConcreteConversationInfo *> *)conversations
                 completion:(nullable void (^)(NSArray<JConcreteConversationInfo *> *insertConversations, NSArray<JConcreteConversationInfo *> *updateConversations))completeBlock;
- (nullable JConcreteConversationInfo *)getConversationInfo:(JConversation *)conversation;
- (void)deleteConversationInfoBy:(JConversation *)conversation;
- (NSArray<JConcreteConversationInfo *> *)getConversationInfoList;
- (NSArray<JConversationInfo *> *)getTopConversationInfoListWithTypes:(NSArray<NSNumber *> *)conversationTypes
                                                                count:(int)count
                                                            timestamp:(long long)ts
                                                            direction:(JPullDirection)direction;
- (NSArray<JConversationInfo *> *)getConversationInfoListWith:(JGetConversationOptions *)options;
- (void)setDraft:(NSString *)draft
  inConversation:(JConversation *)conversation;
- (void)clearDraftInConversation:(JConversation *)conversation;
- (void)clearUnreadCountBy:(JConversation *)conversation
                  msgIndex:(long long)msgIndex;
- (void)updateLastMessage:(JConcreteMessage *)message;
- (void)setMute:(BOOL)isMute
   conversation:(JConversation *)conversation;
- (void)setTop:(BOOL)isTop
          time:(long long)time
  conversation:(JConversation *)conversation;
- (void)setUnread:(BOOL)isUnread
     conversation:(JConversation *)conversation;
- (void)clearUnreadTag;
- (int)getTotalUnreadCount;
- (int)getUnreadCountWithTypes:(NSArray<NSNumber *> *)conversationTypes;
- (int)getUnreadCountWithTag:(NSString *)tagId;
- (void)setMentionInfo:(JConversation *)conversation
       mentionInfoJson:(NSString *)mentionInfoJson;
- (void)clearMentionInfo;
- (void)clearTotalUnreadCount;
- (void)updateTime:(long long)time
   forConversation:(JConversation *)conversation;
- (void)clearLastMessage:(JConversation *)conversation;
- (void)updateLastMessageWithoutIndex:(JConcreteMessage *)message;
- (void)setLastMessageHasRead:(JConversation *)conversation;
- (void)updateLastMessageState:(JConversation *)conversation
                         state:(JMessageState)state
               withClientMsgNo:(long long)clientMsgNo;
- (void)setTopConversationsOrderType:(JTopConversationsOrderType)type;

#pragma mark - conversation tag info table
- (void)createConversationTag:(JConversationTagInfo *)tagInfo;
- (void)destroyConversationTag:(NSString *)tagId;
- (void)updateConversationTagName:(NSString *)name
                            forId:(NSString *)tagId;
- (NSArray <JConversationTagInfo *> *)getConversationTagInfoList;
- (NSArray <JConversationTagInfo *> *)getTagsForConversation:(JConversation *)conversation;
- (void)clearConversationTags;

#pragma mark - conversation tag table
- (void)updateConversationTag:(NSArray <JConcreteConversationInfo *>*)conversations;
- (void)addConversations:(NSArray <JConversation *> *)conversations
                   toTag:(NSString *)tagId;
- (void)removeConversations:(NSArray <JConversation *> *)conversations
                    fromTag:(NSString *)tagId;

#pragma mark - message table
- (void)insertMessages:(NSArray<JConcreteMessage *> *)messages;
- (nullable JConcreteMessage *)getMessageWithMessageId:(NSString *)messageId
                                           currentTime:(long long)now;
- (void)updateMessageAfterSend:(long long)clientMsgNo
                     messageId:(NSString *)messageId
                     timestamp:(long long)timestamp
                         seqNo:(long long)seqNo
              groupMemberCount:(int)count;
- (void)updateMessageAfterSendWithClientUid:(NSString *)clientUid
                                  messageId:(NSString *)messageId
                                  timestamp:(long long)timestamp
                                      seqNo:(long long)seqNo
                           groupMemberCount:(int)count;
- (void)updateMessageContent:(JMessageContent *)content
                 contentType:(NSString *)type
               withMessageId:(NSString *)messageId;
- (void)updateMessageContent:(JMessageContent *)content
                 contentType:(NSString *)type
             withClientMsgNo:(long long)clientMsgNo;
- (void)setMessageFlags:(int)flags
          withMessageId:(NSString *)messageId;
- (void)updateDestroyTime:(long long)destroyTime
            withMessageId:(NSString *)messageId;
- (void)updateMessage:(JConcreteMessage *)message;
- (void)setMessagesRead:(NSArray <NSString *> *)messageIds
               readTime:(long long)readTime;
- (void)setGroupMessageReadInfo:(NSDictionary <NSString *, JGroupMessageReadInfo *> *)msgs;
//- (NSArray<JMessage *> *)getMessagesFrom:(JConversation *)conversation
//                                   count:(int)count
//                                    time:(long long)time
//                               direction:(JPullDirection)direction
//                            contentTypes:(NSArray<NSString *> *)contentTypes
//                             currentTime:(long long)now;
- (void)deleteMessageByClientIds:(NSArray <NSNumber *> *)clientMsgNos;
- (void)deleteMessageByMessageIds:(NSArray <NSString *> *)messageIds;
- (void)clearMessagesIn:(JConversation *)conversation startTime:(long long)startTime senderId:(NSString *)senderId;
- (void)customUpdateMessageContent:(JMessageContent *)content
                       contentType:(NSString *)type
                    inConversation:(JConversation *)conversation
                    startTime:(long long)startTime
                      endTime:(long long)endTime
                     senderId:(NSString *)senderId;
- (void)purgeMessagesBefore:(long long)timestamp
          conversationTypes:(NSArray<NSNumber *> *)conversationTypes;
- (NSArray<JMessage *> *)getMessagesByMessageIds:(NSArray<NSString *> *)messageIds;
- (NSArray<JMessage *> *)getMessagesByClientMsgNos:(NSArray<NSNumber *> *)clientMsgNos;
- (void)setMessageState:(JMessageState)state
        withClientMsgNo:(long long)clientMsgNo;
- (NSArray<JMessage *> *)searchMessagesWithContent:(nullable NSString *)searchContent
                                             count:(int)count
                                              time:(long long)time
                                     pullDirection:(JPullDirection)pullDirection
                                      contentTypes:(nullable NSArray<NSString *> *)contentTypes
                                           senders:(nullable NSArray<NSString *> *)senderUserIds
                                            states:(nullable NSArray<NSNumber *> *)messageStates
                                     conversations:(nullable NSArray<JConversation *> *)conversations
                                 conversationTypes:(nullable NSArray<NSNumber *> *)conversationTypes
                                       currentTime:(long long)now;
- (NSString *)getLocalAttributeByMessageId:(NSString *)messageId;
- (void)setLocalAttribute:(NSString *)attribute forMessage:(NSString *)messageId;
- (NSString *)getLocalAttributeByClientMsgNo:(long long)clientMsgNo;
- (void)setLocalAttribute:(NSString *)attribute forClientMsgNo:(long long)clientMsgNo;
- (JConcreteMessage *)getLastMessage:(JConversation *)conversation
                         currentTime:(long long)now;
- (void)clearChatroomMessageExclude:(NSArray <NSString *> *)chatroomIds;
- (void)clearChatroomMessage:(NSString *)chatroomId;
- (NSArray <JSearchConversationsResult *> *)searchMessageInConversations:(JQueryMessageOptions *)option
                                                             currentTime:(long long)now;
- (void)batchSetStateFail;

#pragma mark - user table
- (JUserInfo *)getUserInfo:(NSString *)userId;
- (JGroupInfo *)getGroupInfo:(NSString *)groupId;
- (JGroupMember *)getGroupMember:(NSString *)groupId
                          userId:(NSString *)userId;
- (JFriendInfo *)getFriendInfo:(NSString *)userId;
- (void)insertUserInfos:(NSArray <JUserInfo *> *)userInfos;
- (void)insertGroupInfos:(NSArray <JGroupInfo *> *)groupInfos;
- (void)insertGroupMembers:(NSArray <JGroupMember *> *)members;
- (void)insertFriendInfos:(NSArray <JFriendInfo *> *)friends;
- (NSArray <JUserInfo *> *)getUserInfoList:(NSArray <NSString *> *)userIdList;
- (NSArray <JGroupInfo *> *)getGroupInfoList:(NSArray <NSString *> *)groupIdList;

#pragma mark - reaction table
- (NSArray <JMessageReaction *> *)getMessageReactions:(NSArray <NSString *> *)messageIds;
- (void)setMessageReactions:(NSArray <JMessageReaction *> *)reactions;

#pragma mark - moment table
- (void)insertMoments:(NSArray <JMoment *> *)moments;
- (void)removeMoment:(NSString *)momentId;
- (NSArray <JMoment *> *)getCachedMomentList:(JGetMomentOption *)option;

#pragma mark - E2EE table
- (NSArray <JE2EEInfo *> *)getE2EEInfo:(NSString *)userId;
- (void)updateE2EEInfo:(NSArray <JE2EEInfo *> *)infoList;
@end
NS_ASSUME_NONNULL_END
