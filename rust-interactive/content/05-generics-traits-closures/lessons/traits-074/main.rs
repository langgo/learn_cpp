trait Label {
    const PREFIX: &'static str = "plain";
    fn render(&self) -> String { format!("{}:ready", Self::PREFIX) }
}
struct Plain;
impl Label for Plain {}
struct Alert;
impl Label for Alert { const PREFIX: &'static str = "alert"; }
fn main() { println!("{}", Plain.render()); println!("{}", Alert.render()); }
