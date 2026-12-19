struct Label<'a>(&'a str);
impl std::fmt::Display for Label<'_>{fn fmt(&self,f:&mut std::fmt::Formatter<'_>)->std::fmt::Result{f.pad(self.0)}}
struct Delegated<'a>(&'a str);
impl std::fmt::Display for Delegated<'_>{fn fmt(&self,f:&mut std::fmt::Formatter<'_>)->std::fmt::Result{std::fmt::Display::fmt(self.0,f)}}
fn main(){
    let label=Label("猫虎");
    println!("|{label}|{label:>5}|{label:_^6}|{label:.1}|");
    let delegated=Delegated("猫虎");println!("|{delegated:>5}|{delegated:.1}|");
}
