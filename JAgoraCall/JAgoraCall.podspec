#
# Be sure to run `pod lib lint JugglePre.podspec' to ensure this is a
# valid spec before submitting.
#
# Any lines starting with a # are optional, but their use is encouraged
# To learn more about a Podspec see https://guides.cocoapods.org/syntax/podspec.html
#

Pod::Spec.new do |s|
  s.name             = 'JAgoraCall'
  s.version          = '1.11.0'
  s.summary          = 'Juggle Call With Agora.'

# This description is used to generate tags and improve search results.
#   * Think: What does it do? Why did you write it? What is the focus?
#   * Try to keep it short, snappy and to the point.
#   * Write the description between the DESC delimiters below.
#   * Finally, don't worry about the indent, CocoaPods strips it!

  s.description      = <<-DESC
  Juggle Call With Agora for iOS.
                       DESC

  s.homepage         = 'https://juggle.im/'
  s.license          = { :type => "Copyright", :text => "Copyright 2024 Juggle" }
  s.author           = { 'lifei444' => '14392240@qq.com' }
  s.source           = { :http => 'https://downloads.juggle.im/libs/ios/JAgoraCall/JAgoraCall_v1_11_0.zip', :sha256 => '376b65ab0cc0bacec7e8202690480bc6a11a07909f963962c0574c3152c17890' }

  s.ios.deployment_target = '12.0'
  
  s.vendored_frameworks = 'JAgoraCall.xcframework'
  
  s.dependency "JuggleIM"
  s.dependency "ShengwangRtcEngine_iOS", '4.6.0'
end
