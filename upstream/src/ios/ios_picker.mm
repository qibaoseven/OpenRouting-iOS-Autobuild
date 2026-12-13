#include "ios/ios_main.h"

#ifdef FR_IOS

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#include <QDir>
#include <QFile>
#include <QString>
#include <functional>

#include <QtCore/QString>

// QFileDialog on iOS only hands back a URL into the provider's container. That
// URL is security scoped: without startAccessingSecurityScopedResource() every
// read returns zero bytes, which is exactly what made the router fail with
// "loading_design" errors. So the picker is done natively here: the file is
// copied into our own Documents while the scope is open, and only that copy is
// handed back to the Qt side.
namespace {

std::function<void(QString)> g_callback;

UIViewController* top_view_controller()
{
    UIWindow* key = nil;
    for (UIWindow* w in UIApplication.sharedApplication.windows)
    {
        if (w.isKeyWindow)
        {
            key = w;
            break;
        }
    }
    if (key == nil)
        key = UIApplication.sharedApplication.windows.firstObject;
    UIViewController* vc = key.rootViewController;
    while (vc.presentedViewController != nil)
        vc = vc.presentedViewController;
    return vc;
}

} // namespace

@interface FRPickerDelegate : NSObject <UIDocumentPickerDelegate>
@property(nonatomic, copy) NSString* destDir;
@end

@implementation FRPickerDelegate

- (void)documentPicker:(UIDocumentPickerViewController*)controller
    didPickDocumentsAtURLs:(NSArray<NSURL*>*)urls
{
    NSURL* url = urls.firstObject;
    NSString* saved = nil;
    if (url != nil)
    {
        const BOOL scoped = [url startAccessingSecurityScopedResource];
        NSFileManager* fm = NSFileManager.defaultManager;
        NSString* target = [self.destDir stringByAppendingPathComponent:url.lastPathComponent];
        [fm removeItemAtPath:target error:nil];
        NSError* error = nil;
        if ([fm copyItemAtURL:url toURL:[NSURL fileURLWithPath:target] error:&error])
        {
            saved = target;
        }
        else
        {
            NSLog(@"FRPicker copy failed: %@", error);
        }
        if (scoped)
            [url stopAccessingSecurityScopedResource];
    }
    if (g_callback)
        g_callback(saved != nil ? QString::fromNSString(saved) : QString());
    g_callback = nullptr;
}

- (void)documentPickerWasCancelled:(UIDocumentPickerViewController*)controller
{
    if (g_callback)
        g_callback(QString());
    g_callback = nullptr;
}

@end

namespace ios {

void pick_dsn(const QString& dest_dir, const std::function<void(QString)>& done)
{
    g_callback = done;
    // UIDocumentPickerViewController keeps a weak delegate, so hold it here.
    static FRPickerDelegate* delegate = nil;
    if (delegate == nil)
        delegate = [[FRPickerDelegate alloc] init];
    delegate.destDir = dest_dir.toNSString();

    UIDocumentPickerViewController* picker =
        [[UIDocumentPickerViewController alloc] initWithDocumentTypes:@[ @"public.data" ]
                                                             inMode:UIDocumentPickerModeImport];
    picker.delegate = delegate;
    picker.allowsMultipleSelection = NO;
    [top_view_controller() presentViewController:picker animated:YES completion:nil];
}

} // namespace ios

#endif // FR_IOS
