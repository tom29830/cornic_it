import SwiftUI

struct WelcomeView: View {
    var body: some View {
        VStack(spacing: 30) {
            Image("logo")
                .resizable()
                .scaledToFit()
                .frame(width: 150, height: 150)

            Text("Domotique")
                .font(.largeTitle)
                .fontWeight(.bold)

            Text("Bienvenue chez vous")
                .font(.title2)
                .foregroundColor(.secondary)

            NavigationLink(destination: HomeView()) {
                Text("Entrer")
                    .padding()
                    .background(Color.blue)
                    .foregroundColor(.white)
                    .cornerRadius(10)
            }
        }
        .padding()
    }
}

struct WelcomeView_Previews: PreviewProvider {
    static var previews: some View {
        WelcomeView()
    }
}

