use std::panic::Location;
#[track_caller]
pub fn rejection_site() -> &'static Location<'static> {
    diagnostic_site()
}

#[track_caller]
fn diagnostic_site() -> &'static Location<'static> {
    Location::caller()
}

