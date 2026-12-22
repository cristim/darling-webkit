# darling-webkit

[WebKit](https://webkit.org) for [Darling](https://github.com/darlinghq/darling), based on Apple's [open source release](https://github.com/apple-oss-distributions/WebKit). It provides `JavaScriptCore.framework`, `WebCore.framework`, `WebKitLegacy.framework` and `WebKit.framework`.

| Path | Contents |
|---|---|
| `darling` | Darling's build of WebKit. The comment at the top of [darling/CMakeLists.txt](darling/CMakeLists.txt) explains how it works |
| `Source` | WebKit's sources, with changes for Darling |

## Building

This repository is built as part of Darling, where it's the `src/external/WebKit` submodule. The default build of Darling doesn't include it. Add the `jsc` component for JavaScriptCore only, or `webkit` for all four frameworks:

```sh
cmake -DCOMPONENTS=stock,webkit ..
```

Besides Darling's own dependencies, it needs Perl, Ruby with ERB, `gperf` and `unifdef`.

JavaScriptCore is built for every architecture that Darling is built for. The other three are only built for the 64-bit ones. `WebKit.framework` also has an i386 slice, but it's a stub that only lets 32-bit applications load. See the [build instructions](https://docs.darlinghq.org/build-instructions.html).

## Testing

There are no tests for Darling's build in this repository. Darling has some in `tests/jsc` and `tests/src/webkit_*.m`. Its `webkit.yaml` workflow builds the `webkit` component when this submodule changes, and once a week.

## Updating

The sources are Apple's [`WebKit-7624.2.5.11.4`](https://github.com/apple-oss-distributions/WebKit/tree/WebKit-7624.2.5.11.4). [Updating Sources](https://docs.darlinghq.org/contributing/updating-sources/index.html#updating-sources) describes how to move to a newer release. Besides `darling`, our changes are in `Source/cmake` and the frameworks' `PlatformMac.cmake` files, and in `DARLING` and feature guards in the sources.

## Contributing

See [Contributing](https://docs.darlinghq.org/contributing/index.html) for how to submit a pull request.
