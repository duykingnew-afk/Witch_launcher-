#import <Foundation/Foundation.h>

@class DependencyResolver;

typedef void(^DependencyResolutionCompletion)(NSArray<NSDictionary *> *resolvedDependencies, NSError *error);

@interface DependencyResolver : NSObject

@property (class, readonly) DependencyResolver *shared;

// Resolve all required dependencies for a project (Modrinth or CurseForge)
// Returns flat array of dependency dicts with: project_id, title, version, url, filename, icon_url, source, game_versions, loaders
- (void)resolveDependenciesForProjectId:(NSString *)projectId
                                 source:(NSString *)source // "modrinth" or "curseforge"
                          targetVersion:(NSString *)mcVersion
                           targetLoader:(NSString *)loader
                            completion:(DependencyResolutionCompletion)completion;

// Check if a project is already installed in current profile
- (BOOL)isProjectInstalled:(NSString *)projectId category:(NSString *)category;

// For an entry from resolveDependenciesForProjectId: says whether it must be downloaded. NO when the
// dependency is already satisfied. YES otherwise; when the installed copy is another version than the one
// this mod pins, *replacedFilename is set to that installed file, to delete once the download succeeds.
- (BOOL)dependencyNeedsDownload:(NSDictionary *)dep replacedFilename:(NSString **)replacedFilename;

// Clear cache
- (void)clearCache;

@end