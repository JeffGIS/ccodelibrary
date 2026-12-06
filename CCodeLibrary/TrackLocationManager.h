//
//  TrackLocationManager.h
//  CCodeLibrary
//
//  Created by Jeff Smith on 11/8/23.
//  Copyright © 2023 GSSi. All rights reserved.
//
extern int ii;

#ifndef TrackLocationManager_h
#define TrackLocationManager_h

#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
@import CoreLocation;
#import "WeatherData.h"

@interface TrackRoutePoint : NSObject
@property (nonatomic) INT64 refno;
@property (nonatomic) LLPOINT latlon;
@property (nonatomic) DPOINT UTM;
@property double GPSHeading;
@property int time;
@property WeatherRecord *weather;
@end

@interface RoutePoint : NSObject
@property (nonatomic) INT64 refno;
@property (nonatomic) LLPOINT latlon;
@property (nonatomic) DPOINT UTM;
@property int layer;
@property INT64 layerRefno;
@property double fromPCT, toPCT;
@end


typedef struct {LLPOINT pt;
    int time;
    double GPSHeading;} RoutePointStruct ;
typedef NS_ENUM(NSInteger, Activities)
{
    Vehicle,
    Walking,
};

@class TrackLocationManager;

@protocol TrackLocationManagerDelegate <NSObject>

- (void)locationManager:(TrackLocationManager *)manager
     didUpdateLocations:(LLPOINT)point
             GPSHeading:(double)gpsHeading;
- (void)locationManager:(TrackLocationManager *)manager
       didUpdateHeading:(CLHeading *)newHeading;

@optional
- (void)shouldRefreshScreen:(TrackLocationManager *)manager;
- (void)didMarkVehicleLocation:(TrackLocationManager *)manager;
- (void)didInitiateTracking:(TrackLocationManager *)manager;
- (void)didInitiateRoute:(TrackLocationManager *)manager;
- (void)trackRouteChanged:(TrackLocationManager *)manager;

@end

@interface TrackLocationManager : NSObject<CLLocationManagerDelegate,AVAudioPlayerDelegate>
@property (nonatomic, weak) id <TrackLocationManagerDelegate> delegate;

@property (nonatomic)CLLocationDegrees headingFilter;
@property (nonatomic)CLDeviceOrientation headingOrientation;
@property (nonatomic)CLLocationAccuracy desiredAccuracy;
@property (nonatomic)CLLocationDistance distanceFilter;
@property (nonatomic)CLActivityType activityType;
@property (nonatomic) BOOL allowsBackgroundLocationUpdates;
@property (nonatomic)BOOL pausesLocationUpdatesAutomatically;
@property (nonatomic) double GPSHeading;
@property (nonatomic) double GPSHeadingAccuracy;
@property (nonatomic) double GPSHeadingFromPoints;
@property DPOINT fromUTM, toUTM, atUTM, nextUTM;
@property int atDistance;
@property int nearDistance;
@property int closeDistance;
@property BOOL checkOff;
@property double offDist;
@property int leftOrRight;
@property int lastSide;
@property BOOL checkOffset;
@property LLPOINT currentPoint;
@property DPOINT routeStartPoint;
@property LLPOINT fromPoint;
@property INT64 currentRoutePointNumber;
@property int updateNotificationFrequency;
@property BOOL inSimulationMode;
@property BOOL routeWasSaved;
@property NSString *currentMotionActivity;
@property NSString *previousMotionActivity;
@property Activities currentActivity;
@property Activities previousActivity;
@property int currentActivityStartTime;
@property LLPOINT firstRoutePoint;


- (void)startUpdatingLocation;
- (void)startUpdatingHeading;
- (void)stopUpdatingLocation;
- (void)stopUpdatingHeading;
- (void)requestLocation;
- (void) requestWhenInUseAuthorization;

-(void) exitRouteMode;
-(void) createTwoPointRoute:(LLPOINT)fromLL
                       toLL:(LLPOINT)toLL;
-(void) startSavingLocations;
-(NSArray *) retrieveSavedLocations;
- (void) startSimulation;
- (void) startSimulationAt:(LLPOINT)startPoint;
- (void) stopSimulation;
- (BOOL) pointInMessageList:(INT64)pointID;
- (void) markVehicleLocation;
- (void) startRoute;
- (void) setOffCourseSound:(int) opt
                withVolume:(float)vol;
- (void) startTrackingMotion;
- (void) stopTrackingMotion;
- (void) replayMotion;
- (void)startMotionActivityMonitoring;
- (void)pauseMotionActivityMonitoring;
- (NSString *)getCurrentMotionActivity;
 
@end

#endif /* TrackLocationManager_h */
