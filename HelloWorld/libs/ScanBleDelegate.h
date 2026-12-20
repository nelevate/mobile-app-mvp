/*!
 @header ScanBleDelegate.h
 
 @brief This header defines ScanBle delegates.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/6.
 */
#ifndef ScanBleDelegate_h
#define ScanBleDelegate_h

/*!
 @protocol ScanBleDelegate
 
 @brief This delegate used as the scanning process of BLE device.
 @discussion This delegate will be notified when scanned device signal
 is missing.
 */
@protocol ScanBleDelegate <NSObject>

@required

/*! Triggered when scanned device signal is missing. */
- (void)scanLost:(NSUUID *)uuid withName:(NSString *)name;

@end

#endif /* ScanBleDelegate_h */
