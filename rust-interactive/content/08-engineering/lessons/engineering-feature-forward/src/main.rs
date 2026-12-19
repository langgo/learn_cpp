#[cfg(feature = "verbose")]
fn mode() -> &'static str { "verbose" }
#[cfg(not(feature = "verbose"))]
fn mode() -> &'static str { "quiet" }
fn main() {
    if std::env::args().any(|arg| arg == "--audit-scope") {
        println!("root={} dependency={}", cfg!(feature = "audit"), audit_data::enabled());
        return;
    }
    if std::env::args().any(|arg| arg == "--audit-state") {
        let enabled = audit_data::enabled();
        #[cfg(feature = "via-export")]
        assert_eq!(enabled, exporter::audit_enabled());
        println!("audit={enabled}");
    } else {
        println!("{}", mode());
    }
}
