use std::fmt;
trait Role { fn role(&self) -> &'static str; }
#[derive(Debug)] struct Worker;
impl Role for Worker { fn role(&self) -> &'static str { "ops" } }
impl fmt::Debug for dyn Role + '_ {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result { write!(f, "Role({})", self.role()) }
}
fn main() { let worker = Worker; let dynamic: &dyn Role = &worker; println!("{worker:?} {dynamic:?}"); }
