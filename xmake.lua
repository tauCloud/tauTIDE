set_project("tautide")
set_version("0.1.0-alpha.2")
set_xmakever("3.0.0")

add_rules("mode.debug", "mode.release", "mode.releasedbg")
set_languages("cxx23")
set_warnings("allextra")
set_encodings("utf-8")
if is_plat("windows") then
    add_cxxflags("/Zc:preprocessor", "/permissive-", "/Zc:lambda", "/Zc:__cplusplus")
    -- Use the same CRT for the application and its static dependencies in every mode.
    set_runtimes("MD")
end
if is_plat("android") then
    -- Static archives may be linked into a shared library on Android.
    add_cxflags("-fPIC")
end

option("tests", {default = true, showmenu = true, description = "Build unit tests"})
option("fuzz", {default = false, showmenu = true, description = "Build the libFuzzer targets (clang)"})

local checkout = os.getenv("TAUCLOUD_LOCAL")
add_repositories(checkout and ("tau-local " .. path.join(checkout, "tauRepo"))
                          or "tau-repo https://github.com/tauCloud/tauRepo.git")
add_requires("pace 1.3.10", {configs = {
    cxxstandard = "cxx23", -- Match set_languages above. The PACE package defaults to cxx20.
    runtimes = is_plat("windows") and "MD" or nil, -- see set_runtimes above
    tls = true, crypto = "openssl", certificate_compression = "brotli",
    quic = true,
    http2 = true, http3 = true, websocket = true,
    dns = true, proxy = true,
}})
add_requireconfs("pace.openssl3", {override = true, private = false})
add_linkorders("pace_runtime", "ssl", "crypto")
if has_config("tests") then
    add_requires("doctest")
end

option("protocol", {default = "all", values = {"all", "anytls", "vless", "hysteria2", "vpn"}, showmenu = true})
option("fin_dir", {default = "../tauFIN", showmenu = true})
includes("tau_transfer")
local protocol = get_config("protocol")
if protocol and protocol ~= "vpn" then
    includes(path.join(get_config("fin_dir") or "../tauFIN", "net", "endpoint.lua"))
    includes("tau_proxy")
end
if protocol == "all" or protocol == "vpn" then
    includes("tau_vpn")
end
