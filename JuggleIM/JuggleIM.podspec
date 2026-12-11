
Pod::Spec.new do |s|
  s.name             = 'JuggleIM'
  s.version          = '1.11.0'
  s.summary          = 'Juggle IM SDK.'

# This description is used to generate tags and improve search results.
#   * Think: What does it do? Why did you write it? What is the focus?
#   * Try to keep it short, snappy and to the point.
#   * Write the description between the DESC delimiters below.
#   * Finally, don't worry about the indent, CocoaPods strips it!

  s.description      = <<-DESC
Juggle IM SDK for iOS.
                       DESC

  s.homepage         = 'https://juggle.im/'
  s.license          = { :type => "Copyright", :text => "Copyright 2024 Juggle" }
  s.author           = { 'lifei444' => '14392240@qq.com' }
  s.source           = { :http => 'https://downloads.juggle.im/libs/ios/JuggleIM_v1_11_0.zip', :sha256 => 'c6e49893d85581df098f353d9c834013a752b450a66f9d0ef686b56f9de7ca2d' }

  s.ios.deployment_target = '12.0'
  
  s.vendored_frameworks = 'JuggleIM.xcframework'
  # JuggleIM is a static framework. CocoaPods links its code into the app but does not
  # copy files from inside it, so ship the privacy manifest in a resource bundle.
  s.resource_bundles = {
    'JuggleIM_Privacy' => ['JuggleIM.xcframework/ios-arm64/JuggleIM.framework/PrivacyInfo.xcprivacy']
  }
end
