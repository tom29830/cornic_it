import SwiftUI

struct HomeView: View {
    var body: some View {
        NavigationView {
            VStack(alignment: .leading, spacing: 20) {
                Text("Bienvenue chez vous")
                    .font(.title)
                    .fontWeight(.bold)

                // Ici tu pourras afficher tes infos maison
                Text("🏠 Maison : Cornic Residence")
                Text("🌡️ Température : -- °C")
                Text("💧 Humidité : -- %")
                // Tu peux ajouter ici d'autres infos

                Spacer()
            }
            .padding()
            .navigationTitle("Menu Principal")
        }
    }
}

struct HomeView_Previews: PreviewProvider {
    static var previews: some View {
        HomeView()
    }
}
