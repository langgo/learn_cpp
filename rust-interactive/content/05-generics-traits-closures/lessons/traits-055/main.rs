trait Sound { fn sound(&self) -> &str; }
trait NamedSound: Sound { fn name(&self) -> &str; }

struct Bell;
struct Horn;
impl Sound for Bell { fn sound(&self) -> &str { "ding" } }
impl Sound for Horn { fn sound(&self) -> &str { "beep" } }
impl NamedSound for Bell { fn name(&self) -> &str { "bell" } }

fn hear(source: &dyn Sound) -> &str {
    source.sound()
}

fn main() {
    let bell = Bell;
    let horn = Horn;
    let mut sound: &dyn Sound = &bell;
    println!("{}", sound.sound());
    sound = &horn;
    println!("{}", sound.sound());

    let named: &dyn NamedSound = &bell;
    println!("parent={} child={}", hear(named), named.name());
}
