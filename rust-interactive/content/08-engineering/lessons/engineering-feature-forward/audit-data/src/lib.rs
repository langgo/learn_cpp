pub fn enabled() -> bool {
    cfg!(feature = "audit")
}
