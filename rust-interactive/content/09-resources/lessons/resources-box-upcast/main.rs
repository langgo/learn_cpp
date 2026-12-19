trait Sound { fn sound(&self)->&str; fn ring(&mut self); }
trait NamedSound: Sound { fn name(&self)->&str; }
struct Bell { rings:u32 }
impl Sound for Bell { fn sound(&self)->&str { "ding" } fn ring(&mut self){self.rings+=1;} }
impl NamedSound for Bell { fn name(&self)->&str { "bell" } }
fn hear(source:&dyn Sound)->&str { source.sound() }
fn main(){
    let mut bell=Bell{rings:0};
    let named:&mut dyn NamedSound=&mut bell;
    let parent:&mut dyn Sound=&mut *named;
    parent.ring();
    println!("parent={} child={}",hear(named),named.name());
    println!("rings={}",bell.rings);
    let named:Box<dyn NamedSound>=Box::new(Bell{rings:0});
    let parent:Box<dyn Sound>=named;
    println!("owned={}",parent.sound());
}
